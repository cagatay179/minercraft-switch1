/*
 * gx.h - MinerCraft PSP -> Nintendo Switch uyum katmani.
 * PSP'nin sceGu / sceGum / sceCtrl cagrilarini OpenGL (Mesa/nouveau, EGL) uzerine oturtur,
 * boylece oyun kodu buyuk olcude degismeden calisir.
 */
#ifndef GX_H
#define GX_H

#include <switch.h>
#include <stddef.h>

/* ---------------- PSP tur uyumlulugu ---------------- */
typedef struct { float x, y, z; } ScePspFVector3;
typedef unsigned int SceSize;

/* PSP dugme maskeleri (oyun mantigi bunlari kullanir; Switch dugmeleri main.c'de eslenir) */
#define PSP_CTRL_SELECT   0x000001
#define PSP_CTRL_START    0x000008
#define PSP_CTRL_UP       0x000010
#define PSP_CTRL_RIGHT    0x000020
#define PSP_CTRL_DOWN     0x000040
#define PSP_CTRL_LEFT     0x000080
#define PSP_CTRL_LTRIGGER 0x000100
#define PSP_CTRL_RTRIGGER 0x000200
#define PSP_CTRL_TRIANGLE 0x001000
#define PSP_CTRL_CIRCLE   0x002000
#define PSP_CTRL_CROSS    0x004000
#define PSP_CTRL_SQUARE   0x008000

/* Lx/Ly: PSP gibi 0..255 (128 = orta, Ly yukari = kucuk). Rx/Ry: -1..1 (Ry yukari = +). */
typedef struct { u32 Buttons; unsigned char Lx, Ly; float Rx, Ry; } SceCtrlData;

/* ---------------- GU sabitleri (PSP ile ayni degerler) ---------------- */
#define GU_FALSE 0
#define GU_TRUE  1
#define GU_DIRECT 0

enum { GU_TEXTURE_2D = 1, GU_FOG, GU_BLEND, GU_DEPTH_TEST, GU_CULL_FACE, GU_ALPHA_TEST, GU_SCISSOR_TEST, GU_CLIP_PLANES };
enum { GU_TRIANGLES = 3, GU_LINES = 1, GU_SPRITES = 6 };
enum { GU_PROJECTION = 0, GU_VIEW = 1, GU_MODEL = 2 };

#define GU_TEXTURE_16BIT  (2 << 0)
#define GU_TEXTURE_32BITF (3 << 0)
#define GU_COLOR_5650     (4 << 2)
#define GU_COLOR_4444     (6 << 2)
#define GU_COLOR_8888     (7 << 2)
#define GU_VERTEX_16BIT   (2 << 7)
#define GU_VERTEX_32BITF  (3 << 7)
#define GU_INDEX_16BIT    (2 << 11)
#define GU_TRANSFORM_3D   (0 << 23)
#define GU_TRANSFORM_2D   (1 << 23)

#define GU_COLOR_BUFFER_BIT 0x4000
#define GU_DEPTH_BUFFER_BIT 0x10000

/* kullanilmayan ama kodda gecen sabitler */
enum { GU_PSM_8888 = 3, GU_TFX_MODULATE = 0, GU_TCC_RGBA = 1, GU_NEAREST = 0, GU_CLAMP = 1,
       GU_GREATER = 4, GU_ADD = 0, GU_SRC_ALPHA = 2, GU_ONE_MINUS_SRC_ALPHA = 3,
       GU_CW = 1, GU_GEQUAL = 7, GU_SMOOTH = 1 };

/* ---------------- yasam dongusu ---------------- */
int  gx_init(void);          /* EGL + GL + shader; 0 = basarili */
void gx_shutdown(void);
void gx_log(const char *fmt, ...);

/* ---------------- sceGu karsiliklari ---------------- */
void  sceGuStart(int mode, void *list);
static inline void sceGuFinish(void) {}
static inline void sceGuSync(int a, int b) { (void)a; (void)b; }
static inline void sceDisplayWaitVblankStart(void) {}
void  sceGuSwapBuffers(void);
void  sceGuEnable(int state);
void  sceGuDisable(int state);
void  sceGuDepthMask(int mask);
void  sceGuClearColor(u32 color);
static inline void sceGuClearDepth(unsigned v) { (void)v; }
void  sceGuClear(int flags);
void  sceGuFog(float near_, float far_, u32 color);
void *sceGuGetMemory(int size);
void  sceGuTexImage(int mipmap, int w, int h, int stride, const void *tex);
static inline void sceGuTexMode(int a, int b, int c, int d) { (void)a; (void)b; (void)c; (void)d; }
static inline void sceGuTexFunc(int a, int b) { (void)a; (void)b; }
static inline void sceGuTexFilter(int a, int b) { (void)a; (void)b; }
static inline void sceGuTexWrap(int a, int b) { (void)a; (void)b; }
static inline void sceGuTexScale(float a, float b) { (void)a; (void)b; }
static inline void sceGuTexOffset(float a, float b) { (void)a; (void)b; }
static inline void sceGuAlphaFunc(int a, int b, int c) { (void)a; (void)b; (void)c; }
void  sceGuDrawArray(int prim, int vtype, int count, const void *indices, const void *vertices);

/* ---------------- sceGum karsiliklari ---------------- */
void sceGumMatrixMode(int mode);
void sceGumLoadIdentity(void);
void sceGumPerspective(float fovy_deg, float aspect, float n, float f);
void sceGumTranslate(const ScePspFVector3 *v);
void sceGumScale(const ScePspFVector3 *v);
void sceGumRotateX(float a);
void sceGumRotateY(float a);
void sceGumDrawArray(int prim, int vtype, int count, const void *indices, const void *vertices);

/* ---------------- onbellek bildirimleri (doku yeniden yuklemesi icin) ---------------- */
void sceKernelDcacheWritebackRange(const void *p, unsigned size);
void sceKernelDcacheWritebackAll(void);

/* ---------------- sabit mesh (bolumler): bir kez yuklenir, her karede yeniden gonderilmez ---------------- */
typedef struct { unsigned vbo, ebo; int nv, ni; } GXMesh;
/* vtype: GU_TEXTURE_16BIT | GU_COLOR_5650 veya 4444 | GU_VERTEX_16BIT (12 baytlik VC kose) */
void gx_mesh_make(GXMesh *m, const void *verts, int nv, int vtype, const unsigned short *idx, int ni);
void gx_mesh_free(GXMesh *m);
void gx_mesh_draw(const GXMesh *m, int first, int count);

/* ---------------- zaman ---------------- */
static inline u64 sceKernelGetSystemTimeWide(void) { return armTicksToNs(armGetSystemTick()) / 1000ull; }

#endif
