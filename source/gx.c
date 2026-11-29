/*
 * gx.c - sceGu / sceGum uyum katmani (OpenGL 3.3 core, EGL, Mesa/nouveau).
 * PSP'nin sabit islevli boru hattini tek bir shader ile taklit eder:
 *   doku * kose rengi, alfa testi, sis (goruntu uzayi derinligine gore), karisim.
 */
#include "gx.h"

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <glad/glad.h>

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define W2D 480.0f
#define H2D 272.0f

/* ---------------- gunluk (hata ayiklama icin SD karta yazilir) ---------------- */
void gx_log(const char *fmt, ...) {
    mkdir("sdmc:/switch", 0777);
    mkdir("sdmc:/switch/MinerCraft", 0777);
    FILE *f = fopen("sdmc:/switch/MinerCraft/log.txt", "a");
    if (!f) return;
    va_list ap;
    va_start(ap, fmt);
    vfprintf(f, fmt, ap);
    va_end(ap);
    fputc('\n', f);
    fclose(f);
}

/* ---------------- dokular ---------------- */
typedef struct { const void *ptr; int w, h; GLuint id; int dirty; } Tex;
#define MAXTEX 4

static struct {
    EGLDisplay dpy; EGLContext ctx; EGLSurface surf;
    int w, h, ready;
    GLuint prog, vao, svbo;
    size_t svboCap, svboOff;
    GLint uMVP, uDepthRow, uTex, uUseTex, uFog, uFogRange, uFogCol, uAlpha;
    int mode;
    float m[3][16];
    int texOn, fogOn, alphaOn, cullOn, depthWriteMasked;
    float fogNear, fogFar, fogCol[3];
    float clr[4];
    Tex tex[MAXTEX];
    Tex *cur;
    int frames;
} g;

/* ---------------- 4x4 matris (sutun oncelikli, OpenGL ile ayni) ---------------- */
static void m_ident(float *m) { memset(m, 0, 64); m[0] = m[5] = m[10] = m[15] = 1.0f; }
static void m_mul(float *o, const float *a, const float *b) { /* o = a * b */
    float t[16];
    for (int c = 0; c < 4; c++)
        for (int r = 0; r < 4; r++) {
            float s = 0;
            for (int k = 0; k < 4; k++) s += a[k * 4 + r] * b[c * 4 + k];
            t[c * 4 + r] = s;
        }
    memcpy(o, t, 64);
}

void sceGumMatrixMode(int mode) { g.mode = mode; }
void sceGumLoadIdentity(void) { m_ident(g.m[g.mode]); }
void sceGumPerspective(float fovy, float aspect, float n, float f) {
    float ang = (fovy * 0.5f) * (3.14159265f / 180.0f);
    float cot = cosf(ang) / sinf(ang), t[16];
    m_ident(t);
    t[0] = cot / aspect; t[5] = cot;
    t[10] = (f + n) / (n - f); t[11] = -1.0f;
    t[14] = 2.0f * f * n / (n - f); t[15] = 0.0f;
    m_mul(g.m[g.mode], g.m[g.mode], t);
}
void sceGumTranslate(const ScePspFVector3 *v) {
    float t[16]; m_ident(t);
    t[12] = v->x; t[13] = v->y; t[14] = v->z;
    m_mul(g.m[g.mode], g.m[g.mode], t);
}
void sceGumScale(const ScePspFVector3 *v) {
    float t[16]; m_ident(t);
    t[0] = v->x; t[5] = v->y; t[10] = v->z;
    m_mul(g.m[g.mode], g.m[g.mode], t);
}
void sceGumRotateX(float a) {
    float c = cosf(a), s = sinf(a), t[16]; m_ident(t);
    t[5] = c; t[9] = -s; t[6] = s; t[10] = c;
    m_mul(g.m[g.mode], g.m[g.mode], t);
}
void sceGumRotateY(float a) {
    float c = cosf(a), s = sinf(a), t[16]; m_ident(t);
    t[0] = c; t[8] = s; t[2] = -s; t[10] = c;
    m_mul(g.m[g.mode], g.m[g.mode], t);
}

/* ---------------- shader ---------------- */
static const char *VS =
    "#version 330 core\n"
    "layout(location=0) in vec3 aPos;\n"
    "layout(location=1) in vec2 aTex;\n"
    "layout(location=2) in vec4 aCol;\n"
    "uniform mat4 uMVP;\n"
    "uniform vec4 uDepthRow;\n"
    "out vec2 vTex; out vec4 vCol; out float vDepth;\n"
    "void main() {\n"
    "  vec4 p = vec4(aPos, 1.0);\n"
    "  gl_Position = uMVP * p;\n"
    "  vDepth = -dot(uDepthRow, p);\n"
    "  vTex = aTex; vCol = aCol;\n"
    "}\n";
static const char *FS =
    "#version 330 core\n"
    "in vec2 vTex; in vec4 vCol; in float vDepth;\n"
    "uniform sampler2D uTex;\n"
    "uniform int uUseTex, uFog, uAlpha;\n"
    "uniform vec2 uFogRange;\n"
    "uniform vec3 uFogCol;\n"
    "out vec4 oCol;\n"
    "void main() {\n"
    "  vec4 c = vCol;\n"
    "  if (uUseTex != 0) c *= texture(uTex, vTex);\n"
    "  if (uAlpha != 0 && c.a <= 0.003) discard;\n"
    "  if (uFog != 0) {\n"
    "    float f = clamp((uFogRange.y - vDepth) / (uFogRange.y - uFogRange.x), 0.0, 1.0);\n"
    "    c.rgb = mix(uFogCol, c.rgb, f);\n"
    "  }\n"
    "  oCol = c;\n"
    "}\n";

static GLuint compile(GLenum type, const char *src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, NULL);
    glCompileShader(s);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char buf[1024]; buf[0] = 0;
        glGetShaderInfoLog(s, sizeof(buf), NULL, buf);
        gx_log("shader derleme hatasi (%s): %s", type == GL_VERTEX_SHADER ? "vertex" : "fragment", buf);
        return 0;
    }
    return s;
}

static int make_program(void) {
    GLuint vs = compile(GL_VERTEX_SHADER, VS), fs = compile(GL_FRAGMENT_SHADER, FS);
    if (!vs || !fs) return -1;
    g.prog = glCreateProgram();
    glAttachShader(g.prog, vs);
    glAttachShader(g.prog, fs);
    glLinkProgram(g.prog);
    GLint ok = 0;
    glGetProgramiv(g.prog, GL_LINK_STATUS, &ok);
    if (!ok) {
        char buf[1024]; buf[0] = 0;
        glGetProgramInfoLog(g.prog, sizeof(buf), NULL, buf);
        gx_log("shader baglama hatasi: %s", buf);
        return -1;
    }
    glDeleteShader(vs);
    glDeleteShader(fs);
    g.uMVP = glGetUniformLocation(g.prog, "uMVP");
    g.uDepthRow = glGetUniformLocation(g.prog, "uDepthRow");
    g.uTex = glGetUniformLocation(g.prog, "uTex");
    g.uUseTex = glGetUniformLocation(g.prog, "uUseTex");
    g.uFog = glGetUniformLocation(g.prog, "uFog");
    g.uFogRange = glGetUniformLocation(g.prog, "uFogRange");
    g.uFogCol = glGetUniformLocation(g.prog, "uFogCol");
    g.uAlpha = glGetUniformLocation(g.prog, "uAlpha");
    return 0;
}

/* ---------------- EGL / GL baslatma ---------------- */
int gx_init(void) {
    NWindow *win = nwindowGetDefault();
    nwindowSetDimensions(win, 1280, 720);

    g.dpy = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (!g.dpy) { gx_log("eglGetDisplay basarisiz: %d", eglGetError()); return -1; }
    eglInitialize(g.dpy, NULL, NULL);
    if (eglBindAPI(EGL_OPENGL_API) == EGL_FALSE) { gx_log("eglBindAPI basarisiz: %d", eglGetError()); return -1; }

    static const EGLint fbAttr[] = {
        EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8,
        EGL_DEPTH_SIZE, 24, EGL_STENCIL_SIZE, 8, EGL_NONE
    };
    EGLConfig cfg; EGLint n = 0;
    eglChooseConfig(g.dpy, fbAttr, &cfg, 1, &n);
    if (n == 0) { gx_log("eglChooseConfig: uygun yapilandirma yok"); return -1; }

    g.surf = eglCreateWindowSurface(g.dpy, cfg, win, NULL);
    if (!g.surf) { gx_log("eglCreateWindowSurface basarisiz: %d", eglGetError()); return -1; }

    static const EGLint ctxAttr[] = {
        EGL_CONTEXT_OPENGL_PROFILE_MASK_KHR, EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT_KHR,
        EGL_CONTEXT_MAJOR_VERSION_KHR, 3, EGL_CONTEXT_MINOR_VERSION_KHR, 3, EGL_NONE
    };
    g.ctx = eglCreateContext(g.dpy, cfg, EGL_NO_CONTEXT, ctxAttr);
    if (!g.ctx) { gx_log("eglCreateContext basarisiz: %d", eglGetError()); return -1; }
    eglMakeCurrent(g.dpy, g.surf, g.surf, g.ctx);
    eglSwapInterval(g.dpy, 1);

    if (!gladLoadGL()) { gx_log("gladLoadGL basarisiz"); return -1; }
    gx_log("GL: %s | %s", (const char *)glGetString(GL_VERSION), (const char *)glGetString(GL_RENDERER));

    EGLint w = 1280, h = 720;
    eglQuerySurface(g.dpy, g.surf, EGL_WIDTH, &w);
    eglQuerySurface(g.dpy, g.surf, EGL_HEIGHT, &h);
    g.w = w; g.h = h;

    if (make_program() < 0) return -1;

    glGenVertexArrays(1, &g.vao);
    glBindVertexArray(g.vao);
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);

    glGenBuffers(1, &g.svbo);
    g.svboCap = 8u << 20;
    glBindBuffer(GL_ARRAY_BUFFER, g.svbo);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)g.svboCap, NULL, GL_STREAM_DRAW);
    g.svboOff = 0;

    glUseProgram(g.prog);
    glUniform1i(g.uTex, 0);
    glActiveTexture(GL_TEXTURE0);

    glDepthFunc(GL_LEQUAL);
    glClearDepth(1.0);
    glFrontFace(GL_CW);   /* oyunun uclari, dissan bakinca saat yonunde dizilidir */
    glCullFace(GL_BACK);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    glDisable(GL_CULL_FACE);

    for (int i = 0; i < 3; i++) m_ident(g.m[i]);
    g.mode = GU_MODEL;
    g.fogNear = 10; g.fogFar = 100;
    g.ready = 1;
    return 0;
}

void gx_shutdown(void) {
    if (!g.ready) return;
    g.ready = 0;
    eglMakeCurrent(g.dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    eglDestroyContext(g.dpy, g.ctx);
    eglDestroySurface(g.dpy, g.surf);
    eglTerminate(g.dpy);
}

/* ---------------- kare yonetimi ---------------- */
static u8 arena[8 << 20] __attribute__((aligned(16)));
static size_t arenaOff;

void sceGuStart(int mode, void *list) {
    (void)mode; (void)list;
    arenaOff = 0;
    EGLint w = g.w, h = g.h;
    eglQuerySurface(g.dpy, g.surf, EGL_WIDTH, &w);
    eglQuerySurface(g.dpy, g.surf, EGL_HEIGHT, &h);
    g.w = w; g.h = h;
    glViewport(0, 0, g.w, g.h);
}

void *sceGuGetMemory(int size) {
    size_t n = ((size_t)size + 15) & ~(size_t)15;
    if (arenaOff + n > sizeof(arena)) arenaOff = 0; /* tum cizimler anlik oldugu icin basa sarmak guvenli */
    void *p = arena + arenaOff;
    arenaOff += n;
    return p;
}

void sceGuSwapBuffers(void) {
    if (g.frames < 3) {
        GLenum e = glGetError();
        if (e != GL_NO_ERROR) gx_log("GL hata kodu (kare %d): 0x%x", g.frames, e);
    }
    g.frames++;
    eglSwapBuffers(g.dpy, g.surf);
}

/* ---------------- durum ---------------- */
void sceGuEnable(int s) {
    switch (s) {
    case GU_TEXTURE_2D: g.texOn = 1; break;
    case GU_FOG: g.fogOn = 1; break;
    case GU_ALPHA_TEST: g.alphaOn = 1; break;
    case GU_BLEND: glEnable(GL_BLEND); break;
    case GU_DEPTH_TEST: glEnable(GL_DEPTH_TEST); break;
    case GU_CULL_FACE: g.cullOn = 1; glEnable(GL_CULL_FACE); break;
    default: break;
    }
}
void sceGuDisable(int s) {
    switch (s) {
    case GU_TEXTURE_2D: g.texOn = 0; break;
    case GU_FOG: g.fogOn = 0; break;
    case GU_ALPHA_TEST: g.alphaOn = 0; break;
    case GU_BLEND: glDisable(GL_BLEND); break;
    case GU_DEPTH_TEST: glDisable(GL_DEPTH_TEST); break;
    case GU_CULL_FACE: g.cullOn = 0; glDisable(GL_CULL_FACE); break;
    default: break;
    }
}
/* PSP'de mask = GU_TRUE derinlik YAZMAYI kapatir */
void sceGuDepthMask(int mask) {
    g.depthWriteMasked = mask != 0;
    glDepthMask(mask ? GL_FALSE : GL_TRUE);
}
void sceGuClearColor(u32 c) {
    g.clr[0] = (c & 0xFF) / 255.0f; g.clr[1] = ((c >> 8) & 0xFF) / 255.0f;
    g.clr[2] = ((c >> 16) & 0xFF) / 255.0f; g.clr[3] = ((c >> 24) & 0xFF) / 255.0f;
}
void sceGuClear(int flags) {
    GLbitfield b = 0;
    if (flags & GU_COLOR_BUFFER_BIT) { glClearColor(g.clr[0], g.clr[1], g.clr[2], g.clr[3]); b |= GL_COLOR_BUFFER_BIT; }
    if (flags & GU_DEPTH_BUFFER_BIT) { glDepthMask(GL_TRUE); b |= GL_DEPTH_BUFFER_BIT; }
    if (b) glClear(b);
    glDepthMask(g.depthWriteMasked ? GL_FALSE : GL_TRUE);
}
void sceGuFog(float n, float f, u32 c) {
    g.fogNear = n; g.fogFar = f;
    g.fogCol[0] = (c & 0xFF) / 255.0f; g.fogCol[1] = ((c >> 8) & 0xFF) / 255.0f; g.fogCol[2] = ((c >> 16) & 0xFF) / 255.0f;
}

/* ---------------- doku yukleme ---------------- */
void sceGuTexImage(int mip, int w, int h, int stride, const void *px) {
    (void)mip; (void)stride;
    Tex *t = NULL;
    for (int i = 0; i < MAXTEX; i++) if (g.tex[i].ptr == px) { t = &g.tex[i]; break; }
    if (!t) {
        for (int i = 0; i < MAXTEX; i++) if (!g.tex[i].ptr) { t = &g.tex[i]; break; }
        if (!t) { gx_log("doku tablosu dolu"); return; }
        t->ptr = px; t->w = w; t->h = h;
        glGenTextures(1, &t->id);
        glBindTexture(GL_TEXTURE_2D, t->id);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, px);
        t->dirty = 0;
    } else {
        glBindTexture(GL_TEXTURE_2D, t->id);
        if (t->dirty) {
            glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, px);
            t->dirty = 0;
        }
    }
    g.cur = t;
}
void sceKernelDcacheWritebackRange(const void *p, unsigned size) {
    const u8 *a = (const u8 *)p, *b = a + size;
    for (int i = 0; i < MAXTEX; i++) {
        Tex *t = &g.tex[i];
        if (!t->ptr) continue;
        const u8 *ta = (const u8 *)t->ptr, *tb = ta + (size_t)t->w * t->h * 4;
        if (a < tb && b > ta) t->dirty = 1;
    }
}
void sceKernelDcacheWritebackAll(void) {
    for (int i = 0; i < MAXTEX; i++) if (g.tex[i].ptr) g.tex[i].dirty = 1;
}

/* ---------------- kose cozumleme (PSP kose bicimi -> ortak bicim) ---------------- */
typedef struct { float x, y, z, u, v; u8 c[4]; } SV; /* 24 bayt */

typedef struct { int tex, col, pos, stride, texOff, colOff, posOff; } Lay;
static int alignup(int v, int a) { return (v + a - 1) & ~(a - 1); }
static Lay layout_of(int vt) {
    Lay L; memset(&L, 0, sizeof(L));
    L.tex = vt & 3;
    L.col = (vt >> 2) & 7;
    L.pos = (vt >> 7) & 3;
    int off = 0, maxa = 1;
    if (L.tex) { int sz = L.tex == 3 ? 8 : (L.tex == 2 ? 4 : 2), al = L.tex == 3 ? 4 : (L.tex == 2 ? 2 : 1);
                 off = alignup(off, al); L.texOff = off; off += sz; if (al > maxa) maxa = al; }
    if (L.col) { int sz = L.col == 7 ? 4 : 2, al = sz;
                 off = alignup(off, al); L.colOff = off; off += sz; if (al > maxa) maxa = al; }
    if (L.pos) { int sz = L.pos == 3 ? 12 : (L.pos == 2 ? 6 : 3), al = L.pos == 3 ? 4 : (L.pos == 2 ? 2 : 1);
                 off = alignup(off, al); L.posOff = off; off += sz; if (al > maxa) maxa = al; }
    L.stride = alignup(off, maxa);
    return L;
}

static void fetch(const Lay *L, const u8 *p, SV *o, int is2d, float su, float sv) {
    if (L->tex == 3) {
        float t[2]; memcpy(t, p + L->texOff, 8);
        o->u = t[0] * su; o->v = t[1] * sv;
    } else if (L->tex == 2) {
        unsigned short t[2]; memcpy(t, p + L->texOff, 4);
        o->u = t[0] / 32768.0f; o->v = t[1] / 32768.0f;
    } else o->u = o->v = 0;

    if (L->col == 7) memcpy(o->c, p + L->colOff, 4);
    else if (L->col == 4) {
        unsigned short c; memcpy(&c, p + L->colOff, 2);
        o->c[0] = (u8)(((c & 31) * 255) / 31); o->c[1] = (u8)((((c >> 5) & 63) * 255) / 63);
        o->c[2] = (u8)((((c >> 11) & 31) * 255) / 31); o->c[3] = 255;
    } else if (L->col == 6) {
        unsigned short c; memcpy(&c, p + L->colOff, 2);
        o->c[0] = (u8)((c & 15) * 17); o->c[1] = (u8)(((c >> 4) & 15) * 17);
        o->c[2] = (u8)(((c >> 8) & 15) * 17); o->c[3] = (u8)(((c >> 12) & 15) * 17);
    } else { o->c[0] = o->c[1] = o->c[2] = o->c[3] = 255; }

    if (L->pos == 3) {
        float q[3]; memcpy(q, p + L->posOff, 12);
        o->x = q[0]; o->y = q[1]; o->z = q[2];
    } else {
        short q[3]; memcpy(q, p + L->posOff, 6);
        float k = is2d ? 1.0f : (1.0f / 32768.0f); /* 3B'de 16 bit koordinat -1..1'e normalize edilir */
        o->x = q[0] * k; o->y = q[1] * k; o->z = q[2] * k;
    }
}

/* ---------------- cizim ---------------- */
static void set_attribs(size_t base) {
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(SV), (const void *)(base + 0));
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(SV), (const void *)(base + 12));
    glVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(SV), (const void *)(base + 20));
}

static void apply(int is2d) {
    float mvp[16], mv[16], row[4] = {0, 0, 0, 0};
    if (is2d) {
        memset(mvp, 0, sizeof(mvp));
        mvp[0] = 2.0f / W2D; mvp[5] = -2.0f / H2D; mvp[10] = 1.0f; mvp[12] = -1.0f; mvp[13] = 1.0f; mvp[15] = 1.0f;
    } else {
        m_mul(mv, g.m[GU_VIEW], g.m[GU_MODEL]);
        m_mul(mvp, g.m[GU_PROJECTION], mv);
        row[0] = mv[2]; row[1] = mv[6]; row[2] = mv[10]; row[3] = mv[14];
    }
    glUniformMatrix4fv(g.uMVP, 1, GL_FALSE, mvp);
    glUniform4f(g.uDepthRow, row[0], row[1], row[2], row[3]);
    glUniform1i(g.uUseTex, g.texOn && g.cur != NULL);
    glUniform1i(g.uFog, g.fogOn && !is2d);
    glUniform2f(g.uFogRange, g.fogNear, g.fogFar);
    glUniform3f(g.uFogCol, g.fogCol[0], g.fogCol[1], g.fogCol[2]);
    glUniform1i(g.uAlpha, g.alphaOn);
}

static SV *scratch; static int scratchCap;
static SV *need(int n) {
    if (n > scratchCap) {
        free(scratch);
        scratchCap = n + 4096;
        scratch = (SV *)malloc((size_t)scratchCap * sizeof(SV));
    }
    return scratch;
}

static void stream(GLenum mode, const SV *v, int n) {
    size_t bytes = (size_t)n * sizeof(SV);
    if (bytes > g.svboCap) return;
    glBindBuffer(GL_ARRAY_BUFFER, g.svbo);
    if (g.svboOff + bytes > g.svboCap) {
        glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)g.svboCap, NULL, GL_STREAM_DRAW); /* eski icerigi birak */
        g.svboOff = 0;
    }
    glBufferSubData(GL_ARRAY_BUFFER, (GLintptr)g.svboOff, (GLsizeiptr)bytes, v);
    set_attribs(g.svboOff);
    glDrawArrays(mode, 0, n);
    g.svboOff += (bytes + 15) & ~(size_t)15;
}

void sceGuDrawArray(int prim, int vt, int count, const void *indices, const void *vertices) {
    if (count <= 0 || !vertices || !g.ready) return;
    int is2d = (vt & GU_TRANSFORM_2D) != 0;
    Lay L = layout_of(vt);
    int idx16 = ((vt >> 11) & 3) == 2;
    const u8 *base = (const u8 *)vertices;
    const unsigned short *ix = (const unsigned short *)indices;
    float su = 1.0f, sv = 1.0f;
    if (is2d && g.cur) { su = 1.0f / g.cur->w; sv = 1.0f / g.cur->h; } /* 2B'de doku koordinati texel cinsinden */

    #define VERT(i) (base + (size_t)((idx16 && ix) ? ix[i] : (i)) * L.stride)

    if (prim == GU_SPRITES) {
        int quads = count / 2;
        SV *o = need(quads * 6);
        for (int q = 0; q < quads; q++) {
            SV a, b, A, B, C, D;
            fetch(&L, VERT(q * 2), &a, is2d, su, sv);
            fetch(&L, VERT(q * 2 + 1), &b, is2d, su, sv);
            A = a; B = a; C = b; D = a;
            B.x = b.x; B.u = b.u;
            D.y = b.y; D.v = b.v;
            memcpy(A.c, b.c, 4); memcpy(B.c, b.c, 4); memcpy(D.c, b.c, 4);
            SV *w = o + q * 6;
            w[0] = A; w[1] = B; w[2] = C; w[3] = A; w[4] = C; w[5] = D;
        }
        if (is2d && g.cullOn) glDisable(GL_CULL_FACE);
        apply(is2d);
        stream(GL_TRIANGLES, o, quads * 6);
        if (is2d && g.cullOn) glEnable(GL_CULL_FACE);
        return;
    }
    SV *o = need(count);
    for (int i = 0; i < count; i++) fetch(&L, VERT(i), &o[i], is2d, su, sv);
    if (is2d && g.cullOn) glDisable(GL_CULL_FACE);
    apply(is2d);
    stream(prim == GU_LINES ? GL_LINES : GL_TRIANGLES, o, count);
    if (is2d && g.cullOn) glEnable(GL_CULL_FACE);
    #undef VERT
}
void sceGumDrawArray(int prim, int vt, int count, const void *indices, const void *vertices) {
    sceGuDrawArray(prim, vt, count, indices, vertices);
}

/* ---------------- sabit mesh ---------------- */
void gx_mesh_make(GXMesh *m, const void *verts, int nv, int vt, const unsigned short *idx, int ni) {
    memset(m, 0, sizeof(*m));
    if (!g.ready || nv <= 0 || ni <= 0) return;
    Lay L = layout_of(vt);
    SV *tmp = (SV *)malloc((size_t)nv * sizeof(SV));
    if (!tmp) return;
    for (int i = 0; i < nv; i++) fetch(&L, (const u8 *)verts + (size_t)i * L.stride, &tmp[i], 0, 1.0f, 1.0f);
    glGenBuffers(1, &m->vbo);
    glGenBuffers(1, &m->ebo);
    glBindBuffer(GL_ARRAY_BUFFER, m->vbo);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)((size_t)nv * sizeof(SV)), tmp, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m->ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)((size_t)ni * 2), idx, GL_STATIC_DRAW);
    free(tmp);
    m->nv = nv; m->ni = ni;
}
void gx_mesh_free(GXMesh *m) {
    if (m->vbo) glDeleteBuffers(1, &m->vbo);
    if (m->ebo) glDeleteBuffers(1, &m->ebo);
    memset(m, 0, sizeof(*m));
}
void gx_mesh_draw(const GXMesh *m, int first, int count) {
    if (!m->vbo || count <= 0 || !g.ready) return;
    apply(0);
    glBindBuffer(GL_ARRAY_BUFFER, m->vbo);
    set_attribs(0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m->ebo);
    glDrawElements(GL_TRIANGLES, count, GL_UNSIGNED_SHORT, (const void *)(size_t)((size_t)first * 2));
}
