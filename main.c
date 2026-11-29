/*
 * MinerCraft PSP  -  PSP / PSP Go icin voxel madencilik oyunu (PSPSDK / pspgu)
 *
 * KONTROLLER
 *   Analog              : yuru
 *   Ucgen/X/Kare/Daire  : bakis (yukari / asagi / sola / saga)
 *   START               : zipla (suda yuz). Cift basinca ucus (yaratici modda)
 *   SELECT x2 (cift tik): menu ac / kapat
 *   SELECT basili + KARE: eldeki esyayi at
 *   SELECT basili + UCGEN: envanter ac / kapat
 *   L                   : blok koy / yemek ye / etkilesim (calisma masasi, ocak, yatak, makas)
 *   R                   : kir / saldir (basili tut)
 *   Analog ileri 2 kez  : kos (ileriyi birakinca durur)
 *   D-Pad Sol/Sag       : hotbar sec        D-Pad Yukari: kosu ac / kapat
 *   D-Pad Asagi         : comel (kenardan dusmez) / ucarken alcal
 *   Envanterde KARE     : yigini ikiye bol
 *   Envanterde SELECT + KARE : imlecin ustundeki esyayi at
 *   Hayatta kalma: agac kir -> tahta -> cubuk -> kazma/balta/kurek/kilic (envanter > URETIM)
 *   Comelirken L        : etkilesim yerine blok koyar
 *   Cakmak (demir kulce + cakmak tasi): L ile TNT yak / ates cikar. Ates tahtayi ve yapragi yakar.
 *   Makas (2 demir kulce): L ile koyun kirp, R ile yaprak topla
 *   Yatak (3 yun + 3 tahta): gece uyu; yeniden dogma noktasi olur
 *   Calisma masasi (4 tahta) ve ocak (8 kirma tas) yakininda uretim / eritme yapilir.
 *   Sandik (8 tahta) ve kapi (6 tahta): L ile ac / kapat. Sandikta X: yigini, KARE: 1 tane aktar.
 *   Tarim: capa (2 tahta + 2 cubuk) ile L tarla acar, tohum / havuc L ile ekilir. 4 blok
 *   icinde su varsa tarla islanir ve ekin hizli buyur. 3 bugday = ekmek.
 *   Kova: L ile su kaynagi al / dok. Su akar, kum ve cakil yavasca duser.
 *
 * KARANLIK DUNYA
 *   Magara kapisi kuzey kenardaki dagin onunde (tam ortada ya da kosede) durur. Dag yalnizca kapinin
 *   bulundugu kuzey kenarda yukselir; dunyanin geri kalani aciktir. Ayrica sayili bagimsiz tepeler
 *   rastgele yerlere (kiyi yarimadalari dahil) yukselir. Dogma noktasinin yakininda kirik bir portal harabesi vardir.
 *   ANAHTAR CEKIRDEGI (4 elmas + 6 obsidyen, calisma masasinda uretilir) kapinin onundeki tasa
 *   L ile konur (ya da yere atilir) -> muhur cozulur, icerideki kara portala gir.
 *
 * DUNYA (192x192)
 *   Dogal kiyilar: koylar, yarimadalar, duzensiz goller ve kivrilan akarsular; kopuk ada yoktur,
 *   kara tek parcadir. Kiyida egimli kumsal (genisligi degisir), cakil seritleri ve sig raf.
 *   Kuzey kenarda dag duvari, guneydogu kosede col.
 *   Eski (128x128) kayitlar yeni boyutla uyumsuzdur; yeni dunya baslatilir.
 *
 * KARA SHEERHA (KARANLIK DUNYA BOSS'U)
 *   Karanlik dunyada, kapidan yaklasik 60 blok guneyde duz bir arena vardir; ortasinda dev kara
 *   tank tekerlekli kaplumbaga UYUR (kubbe seklinde, uyurken horlar). Arenanin yakininda ses cikarirsan
 *   (yurumek, kosmak, ziplamak, blok koymak / kirmak) uyanir. Comelerek yurursen sesin duyulmaz.
 *   Uyaniktayken yalnizca yuksek sesler (ziplama, blok koyma/kirma, kosma) onu cekir: o zaman isik
 *   hizinda onunde belirir ve SADECE BAKAR. Hic kimildamazsan ilgisini kaybedip gider; kimildarsan
 *   (hareket, ziplama, blok, vurus) kukrer, arena aydinlanir ve savas baslar.
 *   Yetenekler: agizdan LAZER (blok arkasina sigin, lazer bloklari eritir) ve uzerine SARJLI HUCUM
 *   (yoldaki bloklari ezer; hucum sonrasi yorulur, o an daha cok hasar alir). Canin yarisinda hizlanir.
 *   Yenince arenanin ortasinda portal acilir; girince yeryuzune donersin. Savasta R ile vur, TNT de ise yarar.
 *
 * FINAL: PORTAL CEKIRDEGI, DUNYANIN YIKILISI, VOID VE KARA SEYTAN
 *   Kara Sheerha yenilince arenanin ortasinda eve donus portali acilir. Portala ANAHTAR CEKIRDEGI atarsan
 *   (SELECT + KARE ile esyayi at): 1. cekirdek -> ekran sallanir, portal bozulur (parazit yapar, hala girilebilir).
 *   2. cekirdek -> portal patlar, ekran sallanir, dunya KENARLARDAN baslayarak merkeze dogru yok olur (sonunda ortada kacacak yer kalmaz),
 *   asagi dusersin ve VOID boyutuna gecersin: bos uzayda yuzen, parca parca adalar (karanlik dunya geri gelmez).
 *   VOID karanlik bir atmosfere sahiptir (koyu mor gok, los isik) ama SIS YOKTUR: adalar uzaktan secilir.
 *   Inince agir bir carpma olur.
 *   VOID'de kisa bir sure sonra KARA SEYTAN (yalnizca dev bir kafa ve iki el) yukselir. Elleri sana YAVASCA uzanir:
 *   hedef halkasi seni GECIKMELI takip eder, kosarak kacabilirsin; yere inen el adayi parcalar ve 3 sn yerde yatar.
 *   Yerde yatan ele R ile vur (avucundaki parlayan nokta zayif nokta; TNT de ise yarar): ekranin ustunde CAN BARI vardir.
 *   Eller havadayken de vurulabilir ama yarim hasar verir. Can bitince Seytan yenilir ve yeryuzune donersin.
 *   KAFA SALDIRISI: kafa sarj olur (gozleri yanip soner), sonra seni yemek icin ustune ucar. Yaklasirken (gozler
 *   beyazken) R ile vurursan kafa geri sarsilir ve 4 sn sersemler: vurma firsati. Kendine gelince yerine doner,
 *   bagirir ve kisa bir sure biraz hizlanir. Vuramazsan isirir (yana kosarak kacabilirsin).
 *   VOID'de asagi dusersen ANINDA olursun; olunce yeryuzunde dogarsin. Karanlik dunya yikilirken dibe
 *   dustugunde 2 saniye sonra VOID'e isinlanirsin.
 *
 * ZIGHER BOYUTU
 *   Obsidyenden en az 2 genis x 3 yuksek (cerceve 4x5) bir portal cercevesi yap, icini cakmakla
 *   (ya da herhangi bir atesle) yak -> mor portal acilir. Icinden gecince Zigher boyutuna ulasirsin.
 *   Cercevenin bir blogunu kirarsan portal soner. Kirik portal harabesi 3 obsidyenle onarilabilir.
 *   Dokular ve envanter ikonlari program acilirken kodla uretilir (ek dosya gerekmez)
 *
 * PERFORMANS
 *   Dunya 16x16x16 bolumlere ayrilir. Yalnizca kameranin gordugu bolumler cizilir ve
 *   mesh'i uretilir; bakilmayan bolumler 1.5 saniye sonra bellekten silinir.
 *   Uzaktaki otlar cizilmez, 48 bloktan uzaktaki yaratiklar bekletilir.
 */
#include <switch.h>
#include "gx.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <malloc.h>
#include <sys/stat.h>

/* 0 yapilirsa donanim arka yuz elemesi kapanir */
#define MC_BACKFACE_CULL 1

#define SCR_W 480
#define SCR_H 272
#define BUF_W 512
#define WX 192
#define WY 64
#define WZ 192
#define CS 16
#define NCX (WX / CS)
#define NCZ (WZ / CS)
#define SEA 24
#define RIM_W 18 /* kuzey dag duvarinin genisligi */
#define PI 3.14159265f
#define RGBA(r,g,b,a) (((u32)(a)<<24)|((u32)(b)<<16)|((u32)(g)<<8)|(u32)(r))
#define IDX(x,y,z) ((y)*WX*WZ + (z)*WX + (x))
#define VT3 (GU_TEXTURE_32BITF|GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_3D)

/* ---------------- cikis / ses is parcacigi durumu ---------------- */
static volatile int audioRun = 1;
static Thread audThread;
static int audStarted;
static void sceKernelExitGame(void) {
    audioRun = 0;
    if (audStarted) { threadWaitForExit(&audThread); threadClose(&audThread); audStarted = 0; audoutStopAudioOut(); audoutExit(); }
    gx_shutdown();
    exit(0);
}

/* ---------------- GU ---------------- */
static unsigned int list[4]; /* PSP gorev listesi: Switch'te kullanilmaz */

static void init_gu(void) {
    if (gx_init() != 0) { gx_log("grafik baslatilamadi"); exit(1); }
}

/* ---------------- 2D cizim + yazi tipi (3x5) ---------------- */
typedef struct { u32 c; short x, y, z, pad; } V2;
typedef struct { float u, v; u32 c; float x, y, z; } V3;
typedef struct { float u, v; u32 c; short x, y, z, pad; } V2T;
#define MAXR 6000
static V2 rb[MAXR * 2];
static int rn;

static void flush2d(void) {
    if (!rn) return;
    V2 *m = sceGuGetMemory(rn * 2 * sizeof(V2));
    memcpy(m, rb, rn * 2 * sizeof(V2));
    sceGuDrawArray(GU_SPRITES, GU_COLOR_8888 | GU_VERTEX_16BIT | GU_TRANSFORM_2D, rn * 2, 0, m);
    rn = 0;
}
static void rect(int x, int y, int w, int h, u32 c) {
    if (rn >= MAXR) flush2d();
    V2 *a = &rb[rn * 2];
    a[0].c = c; a[0].x = x;     a[0].y = y;     a[0].z = 0; a[0].pad = 0;
    a[1].c = c; a[1].x = x + w; a[1].y = y + h; a[1].z = 0; a[1].pad = 0;
    rn++;
}

#define G(a,b,c,d,e) (((a)<<12)|((b)<<9)|((c)<<6)|((d)<<3)|(e))
static const char CHS[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ.:-+/!?%,()<>=";
static const unsigned short GL[50] = {
    G(7,5,5,5,7),G(2,6,2,2,7),G(7,1,7,4,7),G(7,1,7,1,7),G(5,5,7,1,1),
    G(7,4,7,1,7),G(7,4,7,5,7),G(7,1,1,1,1),G(7,5,7,5,7),G(7,5,7,1,7),
    G(2,5,7,5,5),G(6,5,6,5,6),G(7,4,4,4,7),G(6,5,5,5,6),G(7,4,6,4,7),
    G(7,4,6,4,4),G(7,4,5,5,7),G(5,5,7,5,5),G(7,2,2,2,7),G(1,1,1,5,2),
    G(5,5,6,5,5),G(4,4,4,4,7),G(5,7,7,5,5),G(7,5,5,5,5),G(2,5,5,5,2),
    G(6,5,6,4,4),G(2,5,5,7,3),G(6,5,6,5,5),G(3,4,2,1,6),G(7,2,2,2,2),
    G(5,5,5,5,7),G(5,5,5,5,2),G(5,5,7,7,5),G(5,5,2,5,5),G(5,5,2,2,2),
    G(7,1,2,4,7),
    G(0,0,0,0,2),G(0,2,0,2,0),G(0,0,7,0,0),G(0,2,7,2,0),G(1,1,2,4,4),
    G(2,2,2,0,2),G(6,1,2,0,2),G(5,1,2,4,5),G(0,0,0,2,4),G(1,2,2,2,1),
    G(4,2,2,2,4),G(1,2,4,2,1),G(4,2,1,2,4),G(0,7,0,7,0)
};
static void text(int x, int y, int s, u32 col, const char *t) {
    for (; *t; t++) {
        char c = *t;
        if (c >= 'a' && c <= 'z') c -= 32;
        const char *p = c ? strchr(CHS, c) : NULL;
        if (p) {
            unsigned short g = GL[p - CHS];
            for (int r = 0; r < 5; r++)
                for (int k = 0; k < 3; k++)
                    if ((g >> (14 - (r * 3 + k))) & 1) rect(x + k * s, y + r * s, s, s, col);
        }
        x += 4 * s;
    }
}
static void ptext(int x, int y, int s, u32 col, const char *t) {
    text(x + 1, y + 1, s, RGBA(0,0,0,200), t);
    text(x, y, s, col, t);
}
static int twidth(const char *t, int s) { return (int)strlen(t) * 4 * s; }
static void ctext(int cx, int y, int s, u32 col, const char *t) { ptext(cx - twidth(t, s) / 2, y, s, col, t); }

/* oyun adi icin 5x5 buyuk harfler (3x5 yazi tipinde M, H gibi gorunuyor) */
static void logo(int cx, int y, int s, u32 col) {
    static const u8 L[10][5] = {
        {17,27,21,17,17}, {14,4,4,4,14},   {17,25,21,19,17}, {31,16,30,16,31}, {30,17,30,18,17}, /* M I N E R */
        {15,16,16,16,15}, {30,17,30,18,17}, {14,17,31,17,17}, {31,16,30,16,16}, {31,4,4,4,4}     /* C R A F T */
    };
    int x = cx - (10 * 6 - 1) * s / 2, d = s / 2 + 1;
    for (int pass = 0; pass < 2; pass++)
        for (int c = 0; c < 10; c++)
            for (int r = 0; r < 5; r++)
                for (int k = 0; k < 5; k++)
                    if (L[c][r] & (16 >> k))
                        rect(x + (c * 6 + k) * s + (pass ? 0 : d), y + r * s + (pass ? 0 : d), s, s, pass ? col : RGBA(30, 22, 16, 230));
}

/* ---------------- yardimcilar ---------------- */
static float clampf(float v, float a, float b) { return v < a ? a : (v > b ? b : v); }
static u32 seed, rngs = 12345;
static u32 rnd(void) { rngs = rngs * 1664525u + 1013904223u; return rngs >> 8; }
static float rndf(void) { return (rnd() & 0xFFFF) / 65536.0f; }
static u32 hsh(int x, int y, int z) {
    u32 h = (u32)x * 374761393u + (u32)y * 668265263u + (u32)z * 2147483629u + seed * 1274126177u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}
static float hf(int x, int y, int z) { return (hsh(x, y, z) & 0xFFFF) / 65535.0f; }
static float sm(float t) { return t * t * (3 - 2 * t); }
static float lerp(float a, float b, float t) { return a + (b - a) * t; }
static float vn2(float x, float z) {
    int ix = (int)floorf(x), iz = (int)floorf(z);
    float fx = sm(x - ix), fz = sm(z - iz);
    return lerp(lerp(hf(ix,0,iz), hf(ix+1,0,iz), fx), lerp(hf(ix,0,iz+1), hf(ix+1,0,iz+1), fx), fz);
}
static float fbm2(float x, float z) {
    float s = 0, a = 0.5f, n = 0;
    for (int i = 0; i < 4; i++) { s += vn2(x, z) * a; n += a; a *= 0.5f; x *= 2; z *= 2; }
    return s / n;
}
static float vn3(float x, float y, float z) {
    int ix = (int)floorf(x), iy = (int)floorf(y), iz = (int)floorf(z);
    float fx = sm(x - ix), fy = sm(y - iy), fz = sm(z - iz);
    float c00 = lerp(hf(ix,iy,iz),     hf(ix+1,iy,iz),     fx);
    float c10 = lerp(hf(ix,iy+1,iz),   hf(ix+1,iy+1,iz),   fx);
    float c01 = lerp(hf(ix,iy,iz+1),   hf(ix+1,iy,iz+1),   fx);
    float c11 = lerp(hf(ix,iy+1,iz+1), hf(ix+1,iy+1,iz+1), fx);
    return lerp(lerp(c00, c10, fy), lerp(c01, c11, fy), fz);
}

/* ---------------- ses efektleri: acilista kodla uretilir, ayri is parcaciginda karistirilir ---------------- */
enum { SN_STONE, SN_WOOD, SN_GRASS, SN_SAND, SN_GLASS, SN_CLOTH, SN_PLACE, SN_HURT, SN_HIT, SN_PICK, SN_EAT, SN_BURP,
       SN_BOOM, SN_FUSE, SN_BEEP, SN_BAA, SN_OINK, SN_GROAN, SN_SHEAR, SN_SPLASH, SN_IGNITE, SN_CLICK, SN_CRAFT,
       SN_BREAKTOOL, SN_SLEEP, SN_DOOR, SN_CHEST, SN_RUMBLE, SN_PORTAL, SN_TANK, SN_ROAR, SN_CHARGE, SN_LASER, SN_COUNT };
#define SRATE 22050
#define SNDMEM (SRATE * 20) /* tum efektlerin toplami ~18.7 sn; tek efekt en cok 2.9 sn (16.16 sayac) */
#define NVOICE 12
#define ASAMP 512
static short sndmem[SNDMEM];
static struct { int off, len; } snds[SN_COUNT];
typedef struct { volatile int on; const short *d; u32 pos, step, end; int vl, vr; } Voice;
static Voice voices[NVOICE];
static int sndVol = 4, audioCh = -1;
static short __attribute__((aligned(64))) abuf[2][ASAMP * 2];

/* ---- GERILIM MUZIGI: Kara Seytan icin kodla uretilir (ornek bellegi gerekmez) ----
 * alcak titresen drone (kucuk ikili uyumsuzluk + tritone), kalp atisi, ince tiz inilti, nefes gibi gurultu,
 * ve yavas inen frigyen 4'lu motif. mus_tgt: ses (0..1), mus_it: gerilim (0..1) */
static volatile float mus_tgt = 0, mus_it = 0;
static float mus_vol, mus_int, mus_ph[10], mus_beat, mus_nt = 9.0f, mus_lp;
static int mus_bc;
static u32 mus_rs = 0x2468ACE1u;
static float sintab[1024];
static inline float msin(float ph) { return sintab[((int)(ph * 1024.0f)) & 1023]; }
static inline void madv(int k, float f) { mus_ph[k] += f * (1.0f / SRATE); if (mus_ph[k] >= 1.0f) mus_ph[k] -= 1.0f; }
static void music_synth(float *L, float *R) {
    static const float NOTE[4] = {220.0f, 207.65f, 220.0f, 233.08f}; /* A - G# - A - Bb */
    mus_vol += (mus_tgt - mus_vol) * (1.0f / (SRATE * 2.5f));
    mus_int += (mus_it - mus_int) * (1.0f / (SRATE * 3.0f));
    if (mus_vol < 0.002f && mus_tgt <= 0.0f) { *L = *R = 0; return; }
    float I = mus_int, lfo = 0.5f + 0.5f * msin(mus_ph[8]), lfo2 = 0.5f + 0.5f * msin(mus_ph[9]);
    madv(8, 0.09f); madv(9, 0.047f);
    /* drone */
    madv(0, 55.0f); madv(1, 55.9f); madv(2, 58.27f); madv(3, 77.78f);
    float d = (msin(mus_ph[0]) + msin(mus_ph[1])) * 0.45f + msin(mus_ph[0] * 2.0f) * 0.22f + msin(mus_ph[0] * 3.0f) * 0.12f;
    d += msin(mus_ph[2]) * 0.40f * (0.2f + 0.8f * I) * lfo;
    d += msin(mus_ph[3]) * 0.30f * I * lfo2;
    d *= 0.55f + 0.45f * lfo2;
    /* kalp atisi: 46 -> 106 bpm */
    float bpm = 46.0f + 60.0f * I;
    mus_beat += bpm / 60.0f * (1.0f / SRATE);
    if (mus_beat >= 1.0f) {
        mus_beat -= 1.0f; mus_bc++;
        if ((mus_bc & 3) == 0 && I > 0.25f) mus_nt = 0.0f; /* her 4 atista bir motif notasi */
    }
    float p = mus_beat, e = 0;
    if (p < 0.12f) { float q = 1.0f - p / 0.12f; e = q * q; }
    else if (p > 0.20f && p < 0.32f) { float q = 1.0f - (p - 0.20f) / 0.12f; e = 0.7f * q * q; }
    madv(7, 38.0f + 42.0f * e);
    float h = (msin(mus_ph[7]) + 0.5f * msin(mus_ph[7] * 2.0f) + 0.3f * msin(mus_ph[7] * 3.0f)) * e * (0.35f + 0.65f * I) * 1.3f; /* PSP hoparloru icin ust harmonikler */
    /* tiz, ince inilti (Eb - E kucuk ikili) */
    madv(4, 1244.5f + 6.0f * msin(mus_ph[8] * 3.0f)); madv(5, 1318.5f);
    float hi = (0.04f + 0.13f * I) * lfo2 * lfo2;
    float hl = msin(mus_ph[4]) * hi, hr = msin(mus_ph[5]) * hi;
    /* nefes gibi gurultu: gerilim yukselince */
    mus_rs ^= mus_rs << 13; mus_rs ^= mus_rs >> 17; mus_rs ^= mus_rs << 5;
    float nz = (float)(mus_rs & 0xFFFF) / 32768.0f - 1.0f;
    mus_lp += (nz - mus_lp) * 0.035f;
    float br = mus_lp * 4.0f * I * I * (0.4f + 0.6f * lfo);
    /* motif */
    float m = 0;
    mus_nt += 1.0f / SRATE;
    if (mus_nt < 3.2f) {
        float q = 1.0f - mus_nt / 3.2f, f = NOTE[(mus_bc >> 2) & 3];
        madv(6, f);
        m = (msin(mus_ph[6]) + 0.35f * msin(mus_ph[6] * 2.0f)) * q * q * 0.30f * clampf((I - 0.2f) * 2.0f, 0.0f, 1.0f);
    }
    float x = d * 0.55f + h + br * 0.5f + m;
    float l = x + hl, r = x + hr;
    l = l / (1.0f + fabsf(l)); r = r / (1.0f + fabsf(r)); /* yumusak sinirlama */
    *L = l * mus_vol; *R = r * mus_vol;
}
static void mix_audio(short *out, int n) {
    static int acc[ASAMP * 2];
    memset(acc, 0, n * 2 * sizeof(int));
    for (int k = 0; k < NVOICE; k++) {
        Voice *v = &voices[k];
        if (!v->on) continue;
        u32 pos = v->pos;
        for (int i = 0; i < n; i++) {
            if (pos >= v->end) { v->on = 0; break; }
            int s = v->d[pos >> 16];
            acc[i * 2] += (s * v->vl) >> 8;
            acc[i * 2 + 1] += (s * v->vr) >> 8;
            pos += v->step;
        }
        v->pos = pos;
    }
    if (mus_vol > 0.002f || mus_tgt > 0.0f) { /* muzik: ana ses seviyesine bagli */
        float g = 8000.0f * sndVol / 5.0f;
        for (int i = 0; i < n; i++) {
            float l, r; music_synth(&l, &r);
            acc[i * 2] += (int)(l * g); acc[i * 2 + 1] += (int)(r * g);
        }
    }
    for (int i = 0; i < n * 2; i++) out[i] = acc[i] > 32767 ? 32767 : (acc[i] < -32768 ? -32768 : acc[i]);
}
/* Switch ses cikisi: mikser PSP gibi 44100 Hz uretir, 48000 Hz'e dogrusal ornekleme ile cevrilir */
#define AOUT_FRAMES 1024                 /* 1024 * 2 kanal * 2 bayt = 0x1000 (sayfa hizali) */
#define AOUT_BYTES  (AOUT_FRAMES * 4)
#define AOUT_BUFS   3
static AudioOutBuffer aoutBuf[AOUT_BUFS];
static short *aoutMem[AOUT_BUFS];
static float aoutRatio = 44100.0f / 48000.0f;
static short srcChunk[ASAMP * 2];
static int srcPos = ASAMP;
static float rsFrac = 1.0f;
static short rsA[2], rsB[2];
static void src_next(short *l, short *r) {
    if (srcPos >= ASAMP) { mix_audio(srcChunk, ASAMP); srcPos = 0; }
    *l = srcChunk[srcPos * 2]; *r = srcChunk[srcPos * 2 + 1]; srcPos++;
}
static void aout_fill(short *dst) {
    for (int i = 0; i < AOUT_FRAMES; i++) {
        while (rsFrac >= 1.0f) { rsA[0] = rsB[0]; rsA[1] = rsB[1]; src_next(&rsB[0], &rsB[1]); rsFrac -= 1.0f; }
        dst[i * 2]     = (short)(rsA[0] + (rsB[0] - rsA[0]) * rsFrac);
        dst[i * 2 + 1] = (short)(rsA[1] + (rsB[1] - rsA[1]) * rsFrac);
        rsFrac += aoutRatio;
    }
}
static void audio_thread(void *arg) {
    (void)arg;
    while (audioRun) {
        AudioOutBuffer *rel = NULL; u32 cnt = 0;
        Result rc = audoutWaitPlayFinish(&rel, &cnt, 100000000ULL);
        while (R_SUCCEEDED(rc) && cnt > 0 && rel) {
            aout_fill((short *)rel->buffer);
            audoutAppendAudioOutBuffer(rel);
            rel = NULL; cnt = 0;
            rc = audoutGetReleasedAudioOutBuffer(&rel, &cnt);
        }
    }
}
static void audio_start(void) {
    if (R_FAILED(audoutInitialize())) { gx_log("audoutInitialize basarisiz"); return; }
    if (R_FAILED(audoutStartAudioOut())) { gx_log("audoutStartAudioOut basarisiz"); audoutExit(); return; }
    u32 rate = audoutGetSampleRate();
    if (rate < 8000) rate = 48000;
    aoutRatio = 44100.0f / (float)rate;
    for (int i = 0; i < AOUT_BUFS; i++) {
        aoutMem[i] = (short *)memalign(0x1000, AOUT_BYTES);
        if (!aoutMem[i]) return;
        memset(aoutMem[i], 0, AOUT_BYTES);
        aout_fill(aoutMem[i]);
        memset(&aoutBuf[i], 0, sizeof(aoutBuf[i]));
        aoutBuf[i].next = NULL;
        aoutBuf[i].buffer = aoutMem[i];
        aoutBuf[i].buffer_size = AOUT_BYTES;
        aoutBuf[i].data_size = AOUT_BYTES;
        aoutBuf[i].data_offset = 0;
        audoutAppendAudioOutBuffer(&aoutBuf[i]);
    }
    if (R_FAILED(threadCreate(&audThread, audio_thread, NULL, NULL, 0x10000, 0x2B, -2))) { gx_log("ses is parcacigi olusturulamadi"); return; }
    threadStart(&audThread);
    audStarted = 1;
}

static u32 nseed = 0x1234567;
static float snoise(void) { nseed ^= nseed << 13; nseed ^= nseed >> 17; nseed ^= nseed << 5; return (nseed & 0xFFFF) / 32768.0f - 1.0f; }
static float saw(float ph) { return 2.0f * (ph - floorf(ph)) - 1.0f; }
static float burst(float t, float at, float k) { return t < at ? 0.0f : expf(-(t - at) * k); }

/* SHEERHA yuruyus sesi: kullanicinin verdigi kayit (22050 Hz, mono, 0.77 sn) */
#define TANK_N 16979
static const short tank_ref[TANK_N] = {
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,0,
0,0,0,0,0,0,2,0,0,0,0,3,0,0,0,0,
0,0,0,3,3,3,0,3,0,0,0,-4,0,0,-4,-4,
-4,-4,0,-4,-8,-4,-4,-8,-8,-8,-8,-4,-8,-8,-8,-12,
-12,-15,-19,-23,-23,-31,-27,-31,-31,-27,-39,-35,-42,-58,-58,-66,
-73,-66,-62,-58,-58,-58,-69,-77,-96,-123,-131,-139,-127,-120,-120,-116,
-131,-150,-181,-228,-243,-255,-235,-228,-224,-204,-204,-212,-258,-285,-312,-386,
-397,-401,-363,-312,-324,-324,-351,-428,-521,-694,-779,-791,-737,-679,-648,-602,
-602,-652,-841,-1045,-1200,-1362,-1335,-1416,-1358,-1138,-1150,-1153,-1381,-1674,-2025,-2673,
-2862,-3024,-2773,-2392,-2449,-2488,-2800,-3229,-3892,-4664,-4957,-4617,-3595,-2881,-2191,-1936,
-2048,-1909,-2476,-2847,-2908,-2388,-930,123,1142,1254,910,590,-579,-887,96,1123,
2542,4255,4602,4648,4309,3533,3232,2874,3510,4151,4259,4953,5632,5146,4907,4934,
5555,6936,8012,10253,11591,11669,11453,9933,8004,7819,8833,9535,11915,13898,15163,15079,
13578,12606,11638,12321,12587,12888,15025,16027,16976,16197,13107,11156,9489,9381,9778,10546,
12186,13366,13505,10839,7665,5358,3198,3692,5327,7375,8787,9408,8976,6025,4602,4050,
3117,4637,6137,8313,10261,10990,10319,8637,6527,4139,5030,7271,8860,10774,12162,12112,
10558,8228,7252,5285,8359,7865,6897,11510,9169,8147,9092,8174,6569,3186,2538,5597,
7614,7734,8722,9655,8043,4513,2056,3391,4266,5574,5663,7051,6939,4783,3368,2118,
687,1628,3217,4621,4521,4077,3800,3128,2006,158,-494,-339,301,1250,2353,3537,
3248,1447,81,-2584,-3082,-2118,46,1971,3514,4598,3148,1659,-197,-798,69,1014,
1724,3734,4093,2561,1443,633,-571,-1512,-1666,-1412,-69,2056,2133,1963,2419,1659,
-282,-1435,-933,-555,-266,-158,-212,-1933,-2152,-4833,-7387,-8355,-6068,-4378,-3510,-3290,
-3491,-4494,-6905,-9096,-9601,-8814,-7105,-5165,-4143,-4413,-4868,-5481,-6461,-7514,-7923,-7233,
-5285,-4791,-4598,-4278,-4760,-5836,-9331,-10554,-10843,-10932,-9443,-7402,-5798,-4972,-5782,-7225,
-9208,-10322,-10376,-9208,-7707,-6276,-5188,-5435,-7144,-8540,-9319,-8988,-8301,-7410,-6303,-5844,
-6272,-7483,-7865,-8255,-8857,-8324,-7206,-5420,-4070,-3935,-2384,-1763,-2168,-2276,-3549,-3510,
-2704,-679,1497,2106,1821,1385,575,-687,-2029,-1855,656,2152,4702,4810,4293,3009,
505,-663,-1929,-856,278,2029,3422,2700,1778,1339,721,424,-96,-201,1041,771,
1747,2299,1582,1261,876,764,837,783,1450,2928,2523,1555,1014,-544,-1477,-1177,
-432,-768,444,598,972,582,-575,-1169,-1994,-1636,-1389,-112,741,810,355,193,
162,-1026,-509,-999,-1292,-640,-316,-85,-501,-174,-741,-1427,-2723,-2048,-1713,-1921,
-1898,-1778,-2017,-2797,-3148,-2511,-2739,-2662,-2982,-2334,-1971,-2376,-3028,-3244,-3769,-3911,
-4178,-4089,-3043,-2368,-2172,-2534,-3680,-3950,-4266,-4745,-4945,-4467,-3769,-2866,-1844,-1936,
-2118,-2615,-3395,-4208,-4004,-3788,-3356,-2368,-1647,-1898,-1782,-2141,-2638,-1929,-1940,-856,
-193,66,-228,-424,204,66,1111,621,1250,1512,2303,-663,1153,4559,3607,6388,
-2060,4282,4212,4586,3533,3395,7429,4953,6226,5886,6430,8266,7055,7572,8035,6677,
7626,8101,8174,6639,5435,6052,6014,8008,6662,7730,8679,6743,8070,7472,9130,8637,
8606,7954,4980,4991,6839,7221,8174,8274,7861,6801,7341,8054,7765,6693,6118,5821,
5161,6268,4629,4475,4035,5084,5211,5335,4795,4120,4390,4463,4401,4606,3491,2068,
1933,2241,1794,1153,2149,2885,2110,1288,571,-301,-521,-802,-501,-1026,-768,-1288,
-1678,-1774,-1331,-1173,-1740,-1265,-1123,-2573,-2557,-2858,-2214,-3013,-3784,-3202,-3225,-3479,
-3495,-3441,-3221,-3541,-3695,-2349,-1277,-721,-694,536,351,428,1068,872,347,4,
-258,-1315,-1651,-1331,166,910,536,744,891,710,-123,-332,-382,-1265,-1882,-1859,
-3205,-3803,-3136,-2584,-1234,-467,139,717,1103,841,390,216,-112,-1493,-2712,-2847,
-2372,-2334,-2183,-1890,-1670,-1593,-54,1366,779,1697,1616,1400,228,-1925,-3329,-4502,
-3333,-1747,-1231,-474,1431,1782,1312,274,-1292,-2403,-3020,-3082,-4289,-3954,-3626,-3344,
-2581,-2014,-1724,-2318,-3070,-3097,-2114,-1925,-2029,-1258,-879,-1030,-1913,-2191,-1605,-644,
-359,-116,224,15,-1146,-1335,-1227,-1639,-1570,-1346,-108,-228,93,181,-756,-1049,
-1736,-1863,-1678,-729,656,2712,3780,4733,4563,3151,2318,1485,532,266,374,1095,
2419,3171,3622,2434,1744,2176,1778,2365,2469,1801,1373,328,324,81,-1038,-35,
1470,2858,3757,4039,3499,2276,1732,189,-1431,-2029,-2129,-2415,-1427,-582,-243,-775,
-1713,-2245,-3884,-4008,-3232,-2496,-2149,-1103,-1744,-2041,-2662,-4077,-3622,-2619,-2870,-2604,
-1948,-1836,-2322,-3850,-4818,-5153,-4976,-4039,-3900,-3927,-3510,-3375,-3375,-4201,-5983,-7217,
-7429,-6947,-5489,-4293,-2881,-2989,-3379,-3796,-4498,-5520,-6122,-5859,-5188,-4212,-3503,-3406,
-3074,-2380,-1990,-1242,-1254,-1007,-783,-93,154,-795,-1852,-2446,-2064,-1882,-945,366,
1570,2476,2642,2214,266,-386,-1346,-1443,-135,177,1393,2808,2743,3063,1844,-93,
-802,-1512,-957,-590,-444,490,675,181,58,-1385,-2519,-2033,-1933,-1219,-451,-58,
-231,-471,-108,-255,-355,347,617,930,1624,1801,1427,-154,-1234,-2002,-2307,-1612,
-725,1053,2808,3341,2554,1774,1173,-197,-1030,-633,428,1597,2523,3229,2743,1589,
1300,806,301,1088,1207,1774,2264,2287,1331,382,-872,-1447,-1173,42,1146,2098,
2658,2353,1805,710,-154,-285,-316,42,1389,2091,1863,1481,1250,1481,563,289,
1115,1431,1582,2542,2523,1678,1088,964,305,594,1080,1531,2565,3749,4039,2816,
895,-440,-1261,-1134,-1373,-1161,-810,-66,401,-420,-2125,-3437,-4945,-4556,-3070,-2797,
-1979,-1423,-1315,-1859,-2735,-4170,-4077,-3491,-1917,150,733,1902,2075,2075,1890,1358,
1134,1142,1813,3028,3306,3283,2866,2388,2422,2357,2484,2816,2901,3614,4050,3846,
2199,872,131,19,274,987,2330,3911,4667,4633,3900,2885,1547,1038,1890,2662,
2924,3896,4883,5138,4559,3884,3244,2642,3090,3996,5107,5586,5728,5169,4494,3780,
2029,2071,2781,4089,5651,6650,7256,6693,6091,5829,5265,5103,5092,5655,5967,6029,
6322,6037,5597,5138,5111,4868,4775,5339,5767,6164,5694,4590,3703,3445,3803,4008,
4185,5273,5925,7005,6858,5636,4814,4000,3009,3267,3915,4058,4351,4451,4949,5258,
4332,3877,3090,3591,5003,5578,5265,5026,3684,2287,1242,409,567,1231,2719,2858,
3402,2812,2249,1477,328,-463,-1126,-957,-509,-39,-436,-208,-798,-1504,-1531,-1358,
-833,-355,579,1146,1030,-694,-2820,-3645,-3761,-3395,-3267,-2091,-401,598,779,694,
-104,-2102,-3553,-4170,-4023,-3398,-3163,-3483,-4127,-5929,-7757,-9138,-9188,-8085,-7067,-5493,
-5713,-6326,-7344,-8486,-10697,-13111,-13674,-13416,-11237,-8587,-6916,-6681,-7302,-8324,-9439,-10685,
-11534,-11900,-10261,-8837,-7587,-7449,-8668,-10924,-13289,-14708,-15572,-15271,-14292,-12363,-10963,-9890,
-10789,-12807,-14654,-16398,-17451,-17582,-16081,-14566,-13269,-14431,-16255,-18184,-19572,-19800,-18647,-16259,
-13104,-10126,-7827,-6307,-6885,-7977,-9466,-10608,-10542,-9208,-6797,-4991,-3815,-4428,-4405,-5867,
-6828,-6924,-5840,-3992,-1763,0,-513,-856,-2110,-3217,-3919,-4478,-3653,-1246,1701,3425,
2893,2060,883,89,-305,100,837,2160,5254,6484,6453,4667,3549,3356,3780,4266,
4737,5813,7360,7549,6399,4899,3464,1936,957,1867,3360,5184,6747,7136,6870,4864,
1852,-455,-1134,-941,351,1956,3707,4367,4251,4097,3070,1840,775,297,887,2716,
3479,2874,1655,903,193,-332,-405,455,2260,3788,3796,2993,1809,1207,27,-737,
-852,166,1184,2156,1767,879,-220,-1045,-1686,-1551,-1859,-1659,-31,825,351,-903,
-2341,-3178,-3881,-3294,-1990,-590,737,1597,1570,949,162,-941,-1909,-2584,-2808,-2199,
-1003,-1088,-1886,-2033,-2395,-2746,-2608,-2731,-1917,-143,455,320,-879,-2195,-3229,-4012,
-4575,-4799,-4081,-2824,-1805,-1902,-2770,-3842,-4490,-5605,-5956,-6214,-5879,-4779,-4428,-4324,
-4459,-4737,-5146,-6037,-6666,-6627,-5566,-3730,-3344,-3726,-4363,-4208,-4502,-4359,-4818,-4444,
-2615,-1547,-1254,-1508,-1393,-1447,-2307,-3418,-4112,-3692,-3124,-1751,-1292,-690,-764,-1439,
-2473,-3719,-3935,-2959,-1427,-436,-58,552,444,918,509,393,-189,494,1809,2442,
3124,2935,2689,2372,1381,552,891,2095,3456,4648,4513,3379,2951,1855,1339,1431,
1990,3159,5211,6315,7537,7229,6083,4799,3576,4154,5069,6546,7487,7823,8000,7410,
5686,4093,2793,3063,4976,6168,7344,7020,6357,5003,3522,2465,1929,2168,3757,5342,
6677,7723,7495,6477,5200,4386,3761,4683,6654,8656,9404,9381,8972,7946,6465,5551,
5304,6372,8482,9709,10122,9859,8247,5886,3950,2503,1956,2530,3842,4953,4826,4316,
3344,1736,505,-212,143,1285,3182,4162,4799,4991,4475,3665,2893,2507,3375,4741,
5670,5902,5763,4799,3476,1967,910,683,1049,2430,4131,5038,3692,1666,58,-1929,
-2218,-2438,-1427,-336,1169,1809,1273,-46,-2098,-2129,-2287,-2870,-1801,-505,251,717,
1242,158,-1863,-2932,-3232,-2122,-374,2133,3452,3626,2453,1728,197,-1512,-1450,-1092,
633,2257,3406,2681,2087,548,-899,-1828,-2172,-1358,278,2129,2500,2388,1261,810,
-891,-1396,-937,77,1740,3067,3190,2048,1011,1084,721,-1065,-1068,-359,1331,2542,
3009,1925,710,-474,-2052,-2368,-1508,-162,1740,2654,2260,1014,42,-343,-474,-39,
1111,3433,4301,4648,4540,3699,2851,1555,987,131,1285,3877,5366,6110,5748,4602,
3286,1786,1358,1358,1805,3560,4853,5038,4374,3441,2010,872,343,791,1821,3097,
4127,3854,2916,1774,532,-417,-741,39,1798,2866,2962,2457,1327,343,-1088,-2037,
-2461,-1701,-305,667,891,-31,-768,-1377,-1852,-2496,-2091,-995,490,1790,1412,463,
-852,-2384,-3942,-4594,-4486,-2851,-868,-478,-1076,-1809,-2731,-4089,-5227,-5015,-5045,-4181,
-3113,-3078,-3506,-4421,-4930,-5539,-6091,-5933,-4880,-2773,-1238,-1493,-1875,-3005,-3599,-3927,
-4154,-3352,-2199,-536,660,953,-50,-1084,-1952,-2754,-2982,-2800,-2110,-710,-424,-274,
-644,-1281,-1744,-2129,-1423,-170,860,1697,1080,644,332,-216,-147,312,1092,1952,
3113,3495,3387,3267,2685,1697,822,39,474,478,1014,1501,629,644,-235,-528,
-513,-170,1558,2048,1628,1817,463,-216,-714,-887,-725,162,1674,2997,3665,3368,
2835,1832,933,868,312,1003,1809,1898,1759,1342,683,818,806,575,528,390,
756,1207,1130,879,-405,-1909,-2638,-3479,-3437,-2395,-1863,-922,-177,-293,-617,-1516,
-2083,-1643,-1558,-1007,-945,-1030,-1381,-1570,-1728,-2600,-3101,-2943,-3016,-2465,-1859,-2071,
-2056,-2642,-3668,-4725,-5906,-5937,-5288,-4471,-3965,-3020,-2804,-2808,-3186,-3449,-3823,-3337,
-2222,-1369,-494,-405,-417,-883,-795,-1049,-1242,-1057,-633,351,1142,1153,841,58,
-382,-910,-1813,-2708,-2827,-2287,-1732,-1416,-2426,-3545,-4016,-4340,-4957,-4174,-3749,-3348,
-3178,-3857,-4625,-5825,-6469,-6704,-6399,-5539,-4031,-2295,-1516,-2083,-2635,-3599,-4610,-4926,
-4710,-4108,-3263,-2257,-876,-999,-779,-1018,-1339,-1408,-1589,-852,-120,852,1435,1177,
671,-166,-825,-748,582,1774,2507,3645,3159,2106,1215,656,463,1173,2561,4081,
4648,4305,3823,2982,1844,1431,1092,1007,2164,3005,3441,4039,3915,3803,3202,2650,
2426,2222,3533,4594,5663,7063,7325,7287,6982,6716,6496,6797,7503,8548,9524,9373,
9825,9485,9512,9856,10029,10199,10635,11013,11190,10994,10388,8953,8710,7688,7680,8147,
8679,9663,9412,9281,8587,8112,6851,6222,6010,5987,6295,6596,6473,5886,5207,4193,
3614,3217,3618,3742,4197,4725,4324,4174,3344,2249,2133,1759,2237,2527,2870,2970,
3063,2758,2033,1786,795,201,737,872,1308,1585,872,135,-864,-1585,-2071,-2137,
-1099,-108,93,393,-189,-690,-1720,-2029,-3190,-3634,-2569,-1798,-1504,-1852,-2777,-3537,
-3603,-4309,-4667,-4837,-3996,-3310,-3391,-4185,-5782,-6511,-6839,-7599,-7676,-6955,-6021,-5354,
-5859,-6068,-6920,-7715,-8533,-8725,-8548,-7364,-6334,-5709,-4733,-5123,-6014,-6361,-6295,-5836,
-5207,-5069,-4556,-3838,-3965,-3927,-4135,-4305,-5165,-4880,-4471,-4289,-3811,-4031,-4019,-4868,
-5836,-6696,-7325,-6573,-5786,-4934,-4440,-5018,-5547,-6230,-6534,-7067,-7348,-6920,-6330,-5555,
-4945,-5192,-6060,-6438,-6858,-7560,-8116,-7584,-6774,-5848,-5528,-5613,-6014,-6878,-7256,-7950,
-7815,-6963,-6369,-5555,-5396,-5454,-5439,-5852,-6457,-6612,-6662,-6079,-5520,-4671,-3873,-3788,
-4262,-4070,-3989,-3827,-2908,-1994,-814,-339,127,-77,-532,-833,-949,-424,-50,864,
1404,1470,1431,953,378,8,-706,-467,42,864,1782,1771,1628,1435,598,-266,
-656,-355,177,1470,1736,1933,1767,1261,795,559,305,150,339,957,2106,1890,
2214,1809,1354,1065,1285,1790,2627,3503,3757,3915,3726,3522,2777,3016,2573,3221,
3846,4328,4567,3896,3425,2461,1674,1242,1659,2330,3746,3838,4116,4147,3977,3456,
2349,1477,1196,2048,2515,3101,3013,2681,2183,1470,1312,984,937,1574,1528,1150,
540,-282,-883,-1223,-1146,-1308,-571,359,636,1339,872,12,-309,-1107,-1396,-1300,
-710,-127,829,1342,1504,467,-247,23,617,1416,2469,3302,4147,4895,4235,3807,
2874,2187,2010,2361,3078,3097,3267,3063,2642,2152,1593,1211,1142,1666,2905,3514,
3472,2905,2214,1531,1373,1292,1855,3074,4081,4806,5188,4864,4031,2893,2280,1593,
1308,2102,2426,2874,2800,2689,2773,2168,1778,1921,2172,2484,2862,2611,1524,123,
-791,-1470,-1612,-1601,-1026,-239,239,1057,710,81,-698,-1192,-1979,-2021,-1196,-613,
374,413,266,-505,-1520,-2214,-2245,-2407,-1771,-1327,-895,-636,-1427,-1632,-2743,-3186,
-2897,-2727,-1848,-1659,-1744,-1663,-1902,-2183,-2349,-2550,-1601,-652,432,1138,698,181,
-428,-1416,-1535,-1327,-841,440,1855,3024,2893,2827,1809,891,258,39,332,579,
1173,1612,1420,825,471,-629,-1285,-1481,-1960,-1886,-1786,-1813,-1582,-1855,-2530,-2878,
-3232,-3314,-2878,-2523,-2187,-2168,-2866,-3553,-4760,-4853,-4926,-4563,-3541,-2939,-2357,-2133,
-1859,-2006,-2989,-3792,-4324,-5015,-4336,-3383,-2935,-2735,-2276,-2577,-2708,-3124,-3476,-3900,
-3406,-2912,-2820,-2723,-2854,-3113,-2885,-2484,-2673,-2673,-2507,-2122,-1578,-1620,-1771,-2449,
-2469,-2361,-2010,-1288,-54,521,991,282,-312,-717,-1423,-1385,-922,-609,-444,-247,
-170,-19,282,-243,-521,-417,185,1157,2110,2746,2935,2249,1126,536,220,-69,
644,1836,2746,2577,2469,1913,1686,1261,687,609,798,1755,2299,2631,2627,2122,
1555,1447,1508,1736,2314,2835,3279,3730,3834,3398,3051,2488,2071,2338,2600,2758,
3325,3784,3591,3545,2484,1944,1720,1890,2037,1855,2496,1609,532,-320,-633,-540,
-312,266,521,1223,1288,1007,652,-69,-1207,-1269,-775,162,1072,964,1304,941,
174,-444,-1142,-1516,-1447,-1254,-922,-914,-625,-1647,-1944,-2264,-2272,-1771,-1157,-490,
-343,-579,-960,-1508,-2218,-2530,-2588,-1751,-721,262,926,1327,987,1238,933,108,
-201,-324,-158,444,444,359,-204,-525,-498,-339,-8,1161,1863,2122,2438,1863,
1204,729,390,366,849,1859,2808,3738,4552,4664,4251,3661,3753,3904,4413,4702,
5547,5829,5674,5778,5165,4756,4343,4347,4556,5686,6615,6696,6693,6357,5821,5443,
5015,5377,5543,6048,7121,7098,6932,6538,6407,6519,6477,6083,5809,5832,5975,6762,
7723,8228,7680,6862,6970,7449,8077,9219,9879,8479,6912,5616,4463,3699,2928,3622,
5080,5667,6207,6129,4914,3954,2692,1755,1234,1142,2272,4031,4841,3884,2920,1177,
980,1474,2438,3182,3036,2638,1840,1111,413,378,-351,-501,305,1319,2415,3452,
3225,2870,1130,-451,-251,-393,355,1431,2233,1890,1053,-112,-1022,-1952,-2496,-343,
926,1790,2384,2588,1979,602,-644,-1281,-2357,-1566,166,1431,1393,694,231,-1076,
-1420,-1651,-1385,-1038,-193,224,447,-158,-1485,-2766,-3977,-4135,-3877,-1798,-1034,-652,
-1157,-2677,-4783,-6496,-7684,-7398,-6318,-4610,-3368,-3433,-3630,-5069,-6997,-9069,-9948,-10114,
-8417,-6882,-4968,-3923,-4710,-5377,-6581,-7742,-8733,-8471,-7325,-6145,-5616,-5721,-6183,-7090,
-7892,-7653,-7217,-6669,-5088,-3503,-2557,-3387,-5597,-7341,-9277,-10284,-9312,-7591,-5277,-3283,
-2426,-2646,-3904,-6264,-8158,-9088,-8911,-7753,-6492,-5088,-3989,-4262,-4837,-5404,-5728,-5798,
-5042,-3684,-2407,-1072,-1531,-1747,-2993,-4320,-5366,-5227,-3738,-1794,162,1173,1107,-849,
-2615,-4239,-5092,-5169,-3221,-347,2048,3032,2550,910,-899,-2241,-2469,-1747,-1034,953,
3055,4054,3429,1771,1014,42,-301,706,2145,3630,5219,5570,4760,2820,852,-729,
-444,1273,3792,6696,7684,7283,5929,4517,2993,2314,1987,3067,4957,7279,8158,7977,
6704,4779,3410,2473,3086,4918,6986,8494,9258,8263,6542,4440,3194,2916,3657,5466,
7912,9373,8860,7533,5740,3830,2052,2195,3198,4671,7009,8143,7726,5856,3896,2083,
656,428,1894,4228,5964,6739,6307,4189,1879,374,-525,937,2314,4448,6168,6126,
5443,3306,1458,-150,-879,50,1404,3043,3649,3194,2176,135,-1558,-2947,-3368,-1624,
-150,1655,2534,1115,-509,-3383,-5559,-6106,-6187,-4760,-2503,-829,46,-451,-2064,-4370,
-6245,-6774,-6419,-4667,-3468,-1400,-606,-1763,-2932,-4621,-5539,-5018,-4266,-2272,-239,440,
841,147,-1547,-3742,-4791,-4644,-3151,-945,852,2357,1443,-85,-1771,-3248,-4351,-4016,
-2245,-282,1292,1612,833,-710,-2500,-3279,-3460,-2881,-1335,0,1412,1720,1520,23,
-2295,-3607,-3738,-2465,-837,1099,1666,1250,351,-1065,-2758,-4320,-5069,-4189,-1547,208,
1701,1358,-501,-2299,-4336,-4883,-4640,-3549,-1902,-405,208,-559,-1848,-4328,-5470,-5867,
-4856,-3730,-2326,-1485,-1373,-1705,-3622,-5856,-6855,-6847,-5261,-3310,-1589,-324,46,-633,
-2646,-4980,-6264,-6126,-4702,-2916,-1288,-540,-771,-1497,-2935,-4675,-5809,-5045,-3487,-2079,
-528,123,-278,-1150,-3036,-3738,-4880,-4637,-2862,-1192,235,845,-42,-2002,-3441,-4077,
-4158,-3499,-1639,606,1639,1335,798,-517,-2727,-3618,-3456,-1767,-116,1724,3209,3140,
1477,-328,-1551,-1774,-1535,-355,1138,2797,3892,3730,2754,883,-285,-235,405,1929,
2947,4640,5489,5207,3958,1558,42,224,1825,4228,5246,6041,6156,5026,3607,2206,
891,995,2654,5169,6758,6936,5655,4397,2245,1138,1555,2268,3344,4262,4860,4154,
2600,1041,305,-447,-498,725,1906,3337,4135,3761,2287,629,-1315,-1759,-1717,-957,
729,1211,1859,1165,-382,-2631,-3298,-3595,-2646,-1184,876,2226,2249,1366,-629,-1751,
-3884,-4012,-2511,-1663,386,1273,1848,1250,-629,-1979,-2284,-3040,-2503,-1285,440,1246,
949,-208,-1682,-3036,-3622,-2303,-964,598,1983,2249,1771,162,-1879,-2426,-2118,-1142,
590,2338,3742,2978,1339,-170,-1196,-2199,-2253,-1531,-139,945,1933,2156,1034,-833,
-2029,-2338,-2758,-2465,-1161,895,2152,1798,609,-783,-2557,-3232,-2858,-1385,-428,590,
1107,683,-1003,-2399,-3298,-3422,-2874,-2149,-995,-490,-783,-1520,-2264,-3028,-4235,-3746,
-2677,-1400,-363,336,463,-220,-1466,-2835,-3202,-2392,-1150,212,2260,2569,2326,1663,
744,-528,-563,-440,181,2430,3591,4451,4027,2854,1890,1782,1524,1308,2087,3213,
4949,5809,5080,4293,3086,2102,2449,3286,3800,4401,5489,5879,5721,4224,2677,2592,
2334,3460,4579,5890,6831,7051,6303,4513,2372,1153,2237,3962,4625,5501,6241,6484,
5038,4286,3252,2476,2986,2897,4351,5142,4733,4594,4301,3140,2299,1636,1817,3167,
4556,4347,4440,3259,2330,852,386,174,-559,1690,1867,2395,2206,-216,336,-390,
-2353,-1774,-1180,-922,420,204,926,2631,62,-1161,-1250,-2345,-1601,-706,96,2438,
2746,31,-3209,-5188,-4768,-2692,-1169,-482,-274,-1192,-706,-995,-1825,-3568,-5327,-5952,
-4559,-2989,-2272,-1034,-1670,-3190,-4070,-4216,-3468,-1099,687,872,-135,-2812,-3460,-3310,
-3425,-3090,-2584,-679,883,1215,721,-428,-1531,-1732,-2218,-2241,-1616,-1431,-1339,-1219,
-1288,-1431,-2341,-3175,-2835,-2075,-910,293,1041,1381,829,-675,-1863,-2060,-1238,-135,
386,1173,1489,1393,409,-883,-1682,-3175,-2646,-1647,270,1339,490,640,798,-1180,
-1126,-513,66,822,1782,3121,2881,710,-814,-1828,-2619,-2793,-2407,-166,2291,3807,
3942,3113,1466,-922,-1844,-2033,-702,1277,1917,3433,4004,2739,895,-922,-1169,-1119,
-316,1234,2415,3221,3950,3638,1844,42,-602,-27,1582,2534,2939,3908,4197,3271,
2199,1130,1292,1875,3124,3938,3927,2762,1285,-555,-2145,-3117,-3360,-3283,-2561,-926,
-139,598,312,-451,-1477,-2669,-2361,-1697,-201,760,598,274,-1335,-2854,-3341,-3329,
-3140,-1786,-1142,-251,320,-112,-301,-987,-1385,-1690,-1462,-1061,-548,197,663,-204,
-1462,-1624,-1458,-1126,66,1616,3043,3522,3101,2064,266,-397,12,795,1558,2484,
4602,5196,3668,2484,1921,1686,1269,1238,1597,2681,3938,4490,3865,3387,2743,2210,
1840,2395,3422,3040,2974,2750,606,-1350,-2380,-2550,-1983,-567,760,1720,2766,2361,
995,-513,-1855,-2827,-2488,-1477,-879,-656,-81,-791,-1740,-2426,-2276,-1246,-563,517,
2029,3109,2704,1848,73,-1493,-1786,-1582,-193,598,2041,3422,2777,1875,679,-108,
-420,-405,-451,-162,671,953,332,-494,-1913,-2357,-2411,-1778,-752,-575,150,424,
366,-293,-1304,-2087,-1801,197,1809,3036,4019,3580,2935,1180,370,-81,228,498,
617,525,289,-301,-1177,-2133,-3580,-4120,-4629,-5192,-4424,-4316,-4066,-3923,-4540,-5157,
-5354,-4937,-5589,-5138,-4351,-4077,-3441,-3811,-4887,-5115,-4625,-4104,-3121,-1906,-1366,-1061,
-1180,-1508,-2959,-4077,-3915,-3510,-2318,-1269,-594,-208,324,147,-1173,-2284,-3595,-3518,
-3387,-2959,-2434,-2831,-2970,-3252,-2955,-2650,-1489,-359,-278,181,355,324,251,-355,
-436,-1416,-1736,-1354,-513,370,1165,1443,648,19,-721,-760,-629,54,1184,1323,
2068,2569,1875,590,-486,-1138,-895,-363,594,1381,899,891,31,-177,-640,-582,
231,231,1227,1412,1393,879,220,359,116,355,1385,2118,3286,3032,2650,1867,
378,-837,-1489,-1161,-995,305,837,536,451,-62,-636,-1385,-1142,-1022,-644,185,
432,783,212,-189,-779,-1790,-1917,-1520,-486,1092,1821,2465,2303,1072,112,-347,
-73,440,1570,2982,3557,3433,2685,1512,19,-390,120,559,1431,2264,2133,1906,
1450,1045,1111,1134,2091,2912,3356,3148,2600,1690,-143,-1157,-1906,-1720,-903,405,
2318,2935,3429,2916,2149,1157,586,660,1207,2615,2723,3016,2449,1497,1080,544,
359,316,737,2025,1925,1697,559,-150,-663,-1377,-1138,-289,1651,2538,3568,3684,
3603,2754,1663,355,378,1400,2203,4868,4652,4895,4008,3506,3140,3074,3695,3503,
3946,3734,3294,3213,2939,1948,1813,2106,3429,4972,5092,5265,5223,3958,2947,1512,
914,1007,2002,2615,2893,3244,2935,2773,1593,1022,355,420,1165,2102,2476,2542,
1794,1794,1404,478,-204,-390,-347,363,1300,1435,567,-787,-1632,-2299,-2052,-1894,
-1092,-571,-31,93,-69,-1543,-2295,-2179,-2326,-2021,-1686,-926,-525,-582,-1065,-2222,
-3572,-3981,-3672,-3406,-2885,-1736,-1585,-1381,-2021,-2955,-3472,-4027,-3406,-3175,-2214,-1963,
-1639,-1636,-2700,-3009,-3653,-4355,-4243,-3649,-2689,-2395,-2438,-2739,-3221,-3807,-4081,-3568,
-2723,-1817,-1385,-1142,-1439,-1697,-2164,-2122,-2465,-2422,-2376,-1798,-285,-498,-810,-1574,
-2777,-3641,-4606,-3861,-3564,-2584,-1902,-1408,-1593,-3584,-4228,-4066,-2905,-1948,-876,309,
328,-984,-2299,-3067,-4301,-4162,-3252,-1427,-1018,-544,798,228,-567,-2280,-3348,-3811,
-3896,-3776,-1921,-660,-278,-1188,-2696,-3113,-3094,-3055,-1693,417,1940,1967,1045,197,
-1736,-3109,-3614,-2928,-2122,-949,2037,4019,2492,775,-1315,-1994,-3059,-3178,-852,1092,
1574,1767,1855,-81,-2114,-3221,-2646,-1778,-702,702,2708,2457,1007,-243,-1335,-1400,
-1026,-351,1963,2677,2743,2735,679,-1528,-2943,-2924,-976,1200,2654,2700,1794,-351,
-2986,-4019,-3456,-1022,899,2010,2646,2654,1427,-39,-2392,-5296,-5586,-3360,424,2642,
3715,3958,2885,420,-1319,-2272,-2233,-1258,818,3429,4220,2835,1157,-621,-2966,-3911,
-2353,517,3097,5894,7804,6820,3491,-771,-3067,-4259,-3919,-1161,3051,6901,9370,9605,
6847,3738,370,-258,1072,3144,5412,7769,8587,7514,4525,957,-424,-1234,104,2665,
5651,7449,7607,5443,2345,-1246,-4293,-5042,-3661,-158,4066,6565,6592,4914,1643,-991,
-3144,-4498,-3773,-717,2372,3395,2341,606,-1809,-4633,-5524,-4941,-2731,255,3784,6141,
4679,1088,-2110,-4336,-5578,-5620,-3846,683,3433,5015,4910,1987,-671,-2588,-2835,-1840,
131,2839,5042,5470,3861,1312,-1535,-2692,-2233,378,3857,6029,7082,6477,3788,683,
-2249,-3518,-2199,301,3101,6149,6947,5566,3348,436,-1543,-2338,-1763,498,3815,5979,
5555,2935,-575,-3240,-5304,-5234,-3452,-513,2438,4775,4714,2735,-806,-3163,-4725,-4895,
-3591,-567,2260,3306,1836,-505,-3148,-5396,-5288,-3811,-1489,690,2750,3368,2341,-1115,
-4031,-5065,-5532,-4540,-1771,1111,2118,2280,1146,-1049,-4613,-7302,-7067,-5192,-2635,301,
1747,1636,-89,-3024,-5366,-7082,-6743,-4918,-1470,941,1894,386,-1555,-4116,-5964,-7290,
-6596,-3738,-1088,1531,2206,1400,-1466,-4930,-7071,-7267,-6554,-3360,-420,1940,2484,1319,
-1273,-4286,-5709,-5782,-4251,-2118,366,1477,1350,-999,-3587,-5018,-5751,-5624,-3279,-193,
2245,2901,1659,-266,-3576,-6747,-7599,-6488,-4193,-1512,906,2515,1447,-1358,-4208,-6604,
-7198,-5659,-3240,-15,2353,2924,1655,-1130,-4158,-5782,-5562,-3422,-706,1477,3780,4525,
2480,-555,-2708,-5130,-5111,-3209,-258,2430,3425,2881,1092,-1555,-4266,-5879,-5613,-3294,
-667,2276,4297,3823,748,-1801,-3020,-4293,-3746,-1944,1373,4089,5261,4293,2461,-432,
-1439,-787,899,2635,4374,6754,7522,5609,2584,-15,-991,-463,737,3121,5466,7603,
7939,5832,2943,505,-528,374,2793,5273,6970,7522,7275,5613,3217,710,-397,1485,
4305,7456,9736,10064,8783,6226,3487,1798,1304,2808,4810,7429,8872,8941,7024,4760,
2773,991,694,1369,3657,6118,7514,7395,5354,3074,775,494,235,702,2820,4748,
6527,6126,3383,474,-1045,-1817,-1038,73,1150,3132,3572,2503,-112,-2966,-4405,-4405,
-2824,-525,1439,3298,3742,2708,0,-2635,-4108,-3626,-2233,12,1551,2403,2064,417,
-1821,-4293,-5219,-5477,-4351,-1848,-309,1072,509,-1354,-2658,-4494,-5416,-6322,-5111,-2951,
-1983,-1489,-2727,-4444,-6099,-6758,-7360,-6639,-4860,-3410,-1389,-1227,-2600,-4687,-6288,-7032,
-7105,-6511,-4968,-2596,-486,-93,-1906,-4073,-5717,-7140,-6939,-6311,-5153,-3221,-1771,-1165,
-2322,-3973,-5805,-6808,-6801,-5447,-3452,-1952,-1493,-1940,-3888,-6249,-7761,-8621,-7263,-4737,
-2746,-806,644,1315,447,-1740,-2403,-1744,-251,1369,2681,3445,2457,1720,987,1616,
1643,1817,2962,3792,4698,4343,2908,1076,-744,-1990,-3078,-2557,-729,2461,5477,5736,
4162,1825,698,644,1011,1612,1925,3225,3803,2858,856,-1805,-2874,-2118,46,2669,
5620,7009,6997,6060,3881,914,-1331,-1308,729,2365,2565,3024,3283,3526,3094,2577,
1886,1832,1755,2079,4247,6145,4980,3761,2438,490,-39,-536,-154,1859,3846,3965,
4583,3545,1828,1412,1150,1177,1551,2083,2646,3518,3136,2272,1979,3086,4100,4135,
4154,4637,4691,4058,3958,3221,1902,2179,2654,2507,1983,2550,3398,4077,4637,3927,
2843,2365,2793,3337,3584,4046,4737,5416,4694,2812,1423,1088,374,-420,459,451,
-930,-729,-420,-1030,-594,-571,351,1420,2222,3190,4521,4502,2550,1026,694,-667,
-1882,-1616,-779,-714,-255,297,1844,2295,1601,-995,-2588,-2712,-1404,1369,490,-1065,
-1354,-1705,-243,-31,-1655,-2847,-2600,-941,795,829,-891,-1007,-8,972,1115,-683,
-1095,-166,100,-154,-247,-282,-1204,-1215,-166,1477,2777,2804,968,-235,-1377,-2781,
-2106,-73,2299,3695,4216,3352,2550,1099,382,-66,-451,-405,-498,-555,-833,-1111,
-417,-1466,-2939,-4027,-3861,-2095,-501,528,-1165,-1952,-2106,-1435,-1184,-1562,-2638,-3113,
-2604,-2750,-3151,-3927,-5072,-5709,-4991,-4922,-5192,-4448,-3043,-2210,-1836,-1678,-2176,-2102,
-1146,-829,-1281,-2338,-2762,-3441,-5038,-5616,-6963,-7603,-7476,-5570,-4131,-3213,-1867,-2237,
-2037,-2928,-3259,-3653,-4455,-4613,-5219,-5524,-6079,-6064,-5393,-5107,-5690,-5512,-4189,-3584,
-2754,-1771,-1940,-1265,-544,621,613,1497,1258,339,-224,-174,-359,85,-625,-1520,
-1053,166,671,-775,-1859,-3321,-3792,-4301,-5034,-3850,-2334,-1612,-1570,-1470,-879,-698,
12,-413,-559,-23,309,602,1562,1153,1053,2203,2854,3121,3553,3406,2854,2503,
1867,860,1080,995,1828,2766,1863,810,-174,-1161,-918,-1227,-960,-62,1315,1682,
2048,2338,2172,2399,2534,2569,2399,2365,2426,3229,3742,3452,2986,825,-189,166,
316,1022,1053,602,158,1103,706,-19,-937,-852,-224,-247,-62,-1246,-1068,-1373,
-1323,-2095,-2989,-2218,-1555,-1026,-1157,-525,-382,77,282,401,-617,-1119,-436,660,
451,521,193,-89,-899,-1632,-2384,-2700,-2287,-679,1057,1416,575,474,1204,1342,
1477,-93,-255,-494,-671,-868,-486,-420,-3043,-3213,1011,1115,2233,-2295,-3028,-3653,
108,-1906,-5296,-4961,-3819,-3097,-1516,-1620,-914,-312,316,2361,-498,-3186,1516,2280,
1292,-1119,-2719,-3070,231,2399,1817,428,1755,3128,3178,3479,2469,2677,5508,5018,
4054,5319,4837,6172,4120,1720,2754,6677,7576,6014,3807,760,1173,2006,3476,3931,
3483,3896,3962,4112,3757,3144,3738,3506,2650,2037,2399,2542,4035,5042,5177,5177,
5354,4980,4374,3584,3584,3711,2642,3838,3746,4081,3830,3881,4262,4814,4806,4509,
3595,2507,2365,2997,3773,3028,2993,2858,3190,2500,1192,440,517,1342,1362,725,
1107,760,424,-409,521,181,-378,96,8,-108,-868,-1697,-2145,-428,-343,-710,
-1713,-1840,-1844,-1288,-1265,-2642,-2646,-2430,-3090,-3580,-4255,-3259,-3433,-3533,-3368,-4116,
-5883,-5207,-5582,-5439,-4706,-5030,-3888,-3290,-3703,-4355,-4575,-4648,-3622,-3418,-3850,-4151,
-4012,-3614,-3935,-3136,-3487,-4502,-4984,-4008,-3560,-2716,-1867,-1686,-598,-579,-1852,-2959,
-2017,-1778,-1092,-447,-447,-424,-1231,-968,-1246,-1369,-1570,-768,-224,158,-613,-116,
613,852,1566,1207,984,1362,1771,2673,1659,926,1231,918,1454,1269,2206,1520,
1497,2384,1863,1825,1566,1956,2407,2993,2870,2631,2928,3356,4544,4856,4432,3869,
3375,3479,3661,3005,2488,3263,4131,4185,3919,2781,2615,2862,2735,3267,3530,3688,
3580,3614,3530,2461,1435,1747,1720,1477,1886,2199,2573,2102,2010,1616,872,1416,
2095,1651,1809,2060,1443,1003,1450,710,93,324,1601,2384,2476,2638,976,428,
648,108,-868,-1686,-328,509,1038,741,-131,-752,-1142,-247,181,-239,-35,-262,
-278,-714,-1759,-2353,-1967,-2091,-1605,-2191,-2608,-1732,-1906,-1639,-2210,-3329,-3503,-3105,
-3422,-4023,-4143,-3344,-2835,-2627,-2773,-3479,-4131,-4112,-4019,-3981,-3965,-3803,-3240,-3190,
-2993,-3584,-4085,-4463,-3722,-3205,-2812,-2480,-2449,-3067,-2750,-3105,-3942,-3452,-2897,-1755,
-1751,-2129,-1798,-2469,-2635,-2743,-2592,-2473,-2168,-1188,-432,-77,170,-656,-1018,-505,
-351,-363,-1014,-586,-316,532,-282,-1431,-1524,-841,-69,-251,309,193,999,1385,
1933,1057,679,671,1196,1084,1146,1605,1443,2206,2214,2299,2052,1566,1632,1921,
1936,1547,1300,1354,1485,1875,1755,1763,1825,2446,2997,3036,2257,1936,2361,2091,
1817,1528,1582,2411,2700,2731,2627,1817,1747,1998,1489,1215,976,760,972,1200,
644,89,96,-482,-1261,-1485,-1574,-1053,-1458,-1744,-1620,-2168,-2129,-2573,-2569,-2260,
-3209,-3163,-3418,-2820,-1778,-2276,-2650,-2006,-1670,-2025,-2141,-2465,-2179,-2473,-2681,-3310,
-4332,-3989,-3896,-2731,-1763,-1956,-2021,-2098,-2002,-1269,-2156,-3186,-2677,-2716,-2353,-2407,
-2623,-2446,-2075,-1601,-1111,-768,-1855,-906,-366,-725,-540,-193,-143,459,-189,0,
-235,-860,-266,-440,-933,-1913,-2017,-2584,-2056,-1763,-1377,-598,-46,1238,1165,733,
239,-401,-451,-764,-1150,-1933,-1562,-926,-648,-536,-185,-906,-494,-216,-154,328,
663,1192,2434,2951,2473,1778,1990,2519,2075,1952,1744,1639,2280,2800,2843,2665,
2731,2619,2380,1805,1061,324,220,-181,193,104,31,-633,-567,-756,-174,-397,
-366,278,1095,1346,825,579,544,1979,2430,1474,-212,-1153,-1119,-621,-42,671,
1616,1300,1038,413,-289,19,-42,864,455,-1111,-2311,-3950,-4953,-4887,-4351,-2561,
-351,617,733,-922,-3553,-6118,-7800,-7572,-6268,-5215,-2897,-1489,-1053,-501,-1960,-2557,
-2716,-1489,135,621,1207,1084,1304,544,-937,-3348,-3186,-903,2276,3946,5697,6858,
5524,3965,2075,667,-852,-1045,1763,4386,4401,4505,4451,3267,2122,2044,2712,3580,
4698,5994,5871,3877,1196,-108,-1180,-2083,-833,1393,4077,6546,7641,7476,5069,3055,
1852,625,1188,2480,3757,5435,5944,5767,4413,2962,2345,3101,3719,4343,4467,3927,
2989,1161,15,-1690,-2839,-1393,359,1250,2824,3533,3055,1551,-270,-197,-1454,-1898,
625,2905,3611,2264,1204,521,-1342,-2804,-2662,-2496,-795,-112,876,648,-1134,-1485,
-1273,-1875,-2064,-471,1254,2214,702,-633,-1890,-4324,-5528,-4961,-4154,-3202,-1165,-15,
964,451,-1454,-2658,-3892,-2476,-1215,-231,694,1632,1740,1281,-19,-933,-760,-432,
1238,1659,2565,1821,1848,251,-806,-1570,-1026,355,1277,3298,4737,3800,1690,-189,
-1531,-3105,-4224,-2403,-579,895,1944,2253,1045,-930,-1512,-1072,-1855,-1555,201,2176,
2480,1497,1589,147,-899,-27,1045,1987,2561,3375,5026,3734,1948,756,201,69,
725,1990,3707,4559,5138,5782,3884,2631,1933,1636,2272,3256,4077,4471,4529,4648,
3202,2345,2476,2793,4687,5906,6461,7044,5227,2970,2704,872,-555,216,2719,3996,
4775,4494,4409,1882,-567,-883,-1578,-1886,-1014,1315,3449,3491,2133,1107,-23,-1558,
-2048,-1616,112,2457,3240,3240,1211,-1238,-1616,-1659,-714,818,2295,4046,4760,4903,
2878,471,-1095,-1269,212,2635,2735,4058,6153,6538,3387,660,-135,-3958,-2631,-960,
4810,4775,6635,4799,-1389,-42,1728,-810,-1690,3124,3834,4085,5096,5686,1146,428,
420,-1099,224,1188,3402,2758,1331,-505,-1639,-2542,-3603,-2708,-937,505,3221,3811,
1948,-1119,-2484,-3059,-3456,-1875,-297,1238,2515,1886,-930,-3954,-6708,-6901,-6218,-5755,
-3275,-2955,-2588,-2731,-4756,-7325,-8779,-9188,-8513,-6943,-3965,-3086,-3082,-3097,-4583,-6411,
-7858,-8583,-7699,-5277,-3244,-3109,-2677,-3368,-4494,-6072,-7105,-5655,-5165,-2932,-1562,-1142,
-2137,-3198,-4563,-4976,-4417,-4289,-2962,-158,1454,1061,648,-1123,-3645,-5385,-5667,-5748,
-4359,-2453,-667,-270,-1404,-3097,-4023,-4490,-3811,-1836,-1038,127,1531,2318,1605,-89,
-1184,-1605,-895,660,1798,2951,2970,2554,1960,143,-482,-1450,-575,1701,2330,3800,
4239,3437,2237,879,409,-417,285,2253,3055,4120,3823,3317,1315,505,-255,-687,
1065,2962,4907,5088,4625,3526,1200,-170,-150,471,1643,2878,5258,5717,3881,1296,
-995,-2179,-1794,-409,775,1921,2800,2488,1223,-93,-1794,-2669,-2673,-1285,-247,147,
729,336,-879,-2237,-2419,-2095,-1057,-467,1393,2179,1103,-374,-2365,-4405,-6064,-5798,
-4143,-2006,-4,1516,1520,-208,-2712,-4008,-3599,-3533,-2997,-1728,-1389,-2561,-4208,-5933,
-6982,-6596,-5173,-2476,-347,598,540,521,-891,-2766,-4532,-4698,-3888,-3603,-1323,463,
1670,1423,960,-62,-999,-1470,-833,193,1701,3271,4112,3429,2384,1798,58,77,
714,941,1053,1709,1956,1643,1277,54,4,282,926,1443,1068,255,787,636,
787,-914,-702,1308,2947,3533,4016,4490,3375,3136,2839,2029,397,-170,972,2037,
2473,2430,2129,1736,1138,231,413,-355,-239,-19,1724,2446,2014,1285,660,-262,
-548,-1632,-1763,-1045,498,2176,2573,1601,170,224,339,-366,131,606,1146,1327,
100,-1786,-3846,-4351,-3576,-2095,-1763,-1250,-1651,-197,12,-3074,-7117,-7040,-6257,-6133,
-4880,-3360,-3595,-3827,-3719,-6199,-8039,-8498,-7499,-6970,-5952,-4228,-3483,-3788,-4652,-5879,
-7233,-7584,-6959,-5400,-5096,-3599,-3506,-4289,-5744,-7302,-8043,-6376,-5184,-3985,-2449,-2160,
-2241,-3803,-5204,-6079,-6033,-5296,-4062,-2935,-1265,-814,-1315,-2156,-4158,-4953,-4937,-3344,
-1778,-374,582,752,876,-548,-2723,-3757,-2642,-1585,-62,1674,2145,2322,1705,251,
-1138,-2523,-1616,185,2187,2442,1354,933,301,-768,-690,-775,247,1855,3861,5099,
4764,3514,2395,1404,366,247,1119,2322,2986,3545,4482,4004,2071,845,814,1616,
2141,3576,5003,5292,4590,2962,1801,1238,1169,2233,4147,5481,6122,6889,6180,4563,
3101,1913,2041,3090,4243,5281,5570,4991,4023,2743,1682,1485,1720,3198,5146,5840,
6538,6457,5493,4008,2095,1782,2654,3607,4714,4926,5045,4343,3275,2457,1076,903,
1906,4000,4829,4957,5103,4741,3514,3094,2461,2372,2646,3379,4147,4247,3580,2758,
1531,702,737,760,1593,2214,2928,3263,2581,1288,351,-224,274,1381,1867,2561,
2885,3495,3383,2530,1501,1107,625,1053,2033,2739,3024,3483,3495,2974,2122,1227,
1655,2125,2183,3271,2800,2473,2102,1690,1022,671,579,1628,2773,2866,1940,1277,
999,424,-54,-116,-386,667,1894,3256,3121,2843,2384,1728,690,-555,-903,-19,
1119,1983,1801,1211,1092,216,-636,-1940,-1717,-1578,-690,123,779,112,-1123,-1551,
-2461,-2160,-1454,-1747,-1882,-1508,-1755,-2191,-3630,-4440,-4463,-4081,-3410,-3155,-2924,-2449,
-2303,-2581,-3788,-4617,-5030,-3869,-2025,-1439,-1971,-2557,-3626,-4343,-5454,-6465,-6716,-6110,
-4860,-3314,-3244,-4517,-5609,-5883,-5717,-6720,-7190,-6160,-4575,-3352,-3368,-4648,-6060,-7152,
-7452,-6789,-6642,-5339,-4509,-3634,-3549,-4212,-4999,-5948,-6264,-5292,-4667,-4305,-3317,-3005,
-2881,-3383,-4679,-5728,-5898,-5234,-4324,-4239,-4467,-4008,-3911,-4208,-4475,-5423,-5987,-5535,
-4031,-2847,-2523,-2600,-2635,-2376,-2835,-3217,-3506,-3641,-1848,-1744,-1049,-1520,-2083,-1342,
-2824,-2847,-3113,-2770,-1435,-216,-274,-1551,-2179,-2191,-2075,-1871,-1852,-1146,-1080,525,
1431,528,-359,-1018,-1034,-856,-239,374,1636,1875,1809,1458,332,-46,-729,-147,
1030,1747,2554,3043,2874,2010,1763,887,266,733,1917,3097,3221,3113,2959,2183,
1736,629,-444,-717,309,968,1157,764,555,-162,-741,-170,-1400,-1890,-1589,-1281,
-1057,-1231,-1342,-1605,-1312,-1659,-933,-837,-374,856,872,579,-42,-1115,-918,-590,
-343,93,177,602,729,-278,-717,-1292,-1011,-845,-401,270,752,1103,1612,1285,
810,-42,-127,270,617,945,2083,2631,3186,3194,2754,1994,1161,1987,2365,3055,
3148,3657,3460,3695,3020,2804,2789,2758,3429,4124,5057,4548,3757,3298,2866,3275,
2878,2735,3591,4548,5489,5663,4432,3734,3194,2824,2253,2287,3391,4872,5377,5034,
4694,3676,3676,3946,3900,3668,3626,4594,4833,4667,3761,2839,2569,3236,4158,4282,
4212,4444,4621,4104,3398,3063,2434,2723,3792,4255,4544,4633,4775,4309,3618,3055,
3043,3634,4664,5447,6006,5084,3580,3337,2461,2330,1921,2164,3194,4100,4876,4197,
3437,2422,1902,1308,648,15,671,1304,1674,1462,108,-825,-868,351,1423,1103,
1454,1138,1983,2025,521,135,-293,814,1921,2770,2600,2989,3537,3113,2176,170,
-201,-19,1258,1655,1817,1512,1416,1840,1732,1319,1269,1358,1936,2380,2195,2064,
1072,316,212,-390,-779,-517,355,1960,2503,1512,336,-413,-903,-586,-247,-663,
-810,-35,494,127,-582,-2048,-2689,-2731,-2638,-2766,-3580,-3360,-2951,-3279,-4019,-5126,
-5555,-4968,-3838,-3776,-3483,-3028,-2411,-2102,-2380,-3904,-5003,-4833,-5177,-4374,-4243,-3738,
-4027,-3483,-3688,-4143,-4644,-4822,-3888,-3738,-3703,-4270,-4590,-4814,-4710,-4671,-4756,-4930,
-4409,-3672,-3009,-2831,-3514,-4278,-5015,-5354,-5045,-4876,-4274,-3016,-1697,-1173,-1431,-2291,
-2388,-2415,-1693,-1747,-2264,-1678,-1701,-1435,-1801,-2723,-3063,-3101,-2546,-1157,-347,-116,
447,586,-984,-3128,-4413,-4004,-1670,467,2187,2808,2947,2164,1049,-548,-2843,-3854,
-3823,-1855,336,2708,3769,4444,4220,2307,1103,220,154,737,1724,1933,2511,2631,
2492,1863,1277,648,536,1763,3074,4401,4617,3464,1072,-193,-957,-2272,-1755,-8,
756,2434,2700,2723,1107,-12,-752,-1593,-2469,-1643,-216,1366,2982,2858,2615,2905,
2881,2812,3013,3414,3676,3726,3151,1713,378,-906,-1119,-729,58,706,2141,2311,
1578,366,-1377,-2619,-3121,-2326,-1612,-617,46,528,864,663,-440,-1574,-1902,-1747,
-1192,42,478,640,278,305,374,150,420,1450,3391,4289,3915,3190,1682,413,
-856,-2172,-2422,-1597,-1138,397,721,953,528,46,-914,-1277,-1778,-1323,-525,1180,
1759,1697,1643,1373,1358,1686,1963,1909,2862,3641,3680,3437,2781,2492,2542,3175,
3780,3699,4467,4586,4710,4629,3410,3151,2569,2939,3236,3668,3568,3749,3931,2978,
1809,833,297,201,914,1099,1713,1354,2133,1917,1014,999,717,1173,1261,1666,
2249,2122,2133,1894,1643,1543,1026,1323,1647,1763,1836,1647,1204,-177,-748,-1177,
-1987,-2118,-1709,-903,-698,-1281,-1697,-2426,-2534,-2955,-3603,-3773,-4286,-3383,-2851,-2168,
-2268,-2743,-2881,-2600,-2341,-1998,-2280,-1809,-1238,-984,-1092,-1855,-1921,-2214,-1990,-1601,
-2326,-2037,-1601,-933,-887,-1389,-2152,-2584,-2727,-2677,-2843,-2446,-2469,-2812,-2789,-2820,
-3711,-4224,-4583,-4702,-4652,-3931,-3915,-3618,-2935,-2935,-3722,-4043,-4027,-3715,-2037,-1663,
-1539,-1477,-386,39,104,-409,-355,-77,39,228,27,-478,-247,343,208,-428,
-775,-1177,-579,-795,-771,-1682,-1983,-1967,-2044,-2091,-2010,-2102,-1686,-1462,-1439,-1462,
-1917,-1558,-1285,-1045,-1350,-1288,-1219,-852,-409,640,991,1196,987,1389,1146,1169,
833,498,779,1234,2199,1902,1909,1840,2125,1551,235,69,-309,401,625,949,
1092,1273,1396,1184,1420,579,729,1929,1728,1524,856,806,1150,1504,2179,2372,
2781,3877,4019,3649,2743,1771,891,980,1474,2037,2746,3780,4081,3877,3641,2970,
2480,2291,2530,2719,3279,3020,2939,2665,2415,1558,933,1632,1705,2453,3275,3009,
2696,2106,1092,625,77,-42,1254,2056,3097,3175,2635,1917,1717,1736,1350,995,
822,937,1585,918,31,-455,-1231,-1659,-1728,-1809,-1080,594,1184,991,35,-1119,
-2550,-2889,-3229,-3483,-1936,-378,-2260,-1065,-355,-1057,-2584,-3209,-2542,-1948,-775,-1041,
-1558,-1281,-1169,-2095,-2704,-3171,-2951,-1813,-1219,-837,-1524,-2561,-3090,-3969,-4548,-4841,
-4451,-3109,-1709,-706,-675,-1207,-1346,-1740,-2388,-2689,-2419,-1481,-976,-640,-667,-1315,
-1088,-1007,-1647,-1261,-1520,-887,-440,-960,-748,-1366,-1944,-1944,-2650,-2075,-1150,23,
490,478,220,-972,-2210,-2218,-2804,-2488,-1292,-351,775,1115,1146,540,-636,-1609,
-1088,-1184,-752,73,1238,2114,1555,822,112,23,185,949,1663,2160,2712,2264,
2156,1423,999,675,1049,2322,2962,3857,3830,3433,3626,3009,2376,1690,2241,3151,
3067,3530,3491,2642,2183,1690,1821,1709,1670,2681,3572,3927,3684,2646,1512,201,
-258,-58,343,1161,2685,3252,3194,2523,1759,1759,1875,1967,2176,3279,4201,4289,
4421,3105,2237,1589,1180,1651,1975,2554,2137,2480,1890,1014,328,359,343,887,
2241,2303,1859,1373,436,123,-347,-625,-258,980,1620,2422,2816,2307,2237,625,
-282,-436,-498,397,1666,2365,2172,1524,575,-158,-652,-825,-822,239,1026,1366,
1817,1312,355,-895,-1115,-868,-1258,-73,791,1115,598,-185,-933,-1724,-1620,-1516,
-336,231,293,590,-12,-1007,-2025,-2997,-2723,-2114,-1790,-933,-301,-729,-1377,-2573,
-3533,-4170,-4644,-3931,-2881,-1809,-1389,-1431,-1771,-3055,-4181,-4621,-5092,-4201,-3884,-3163,
-2492,-2557,-2669,-3503,-4212,-4841,-4930,-4131,-2785,-2110,-2480,-3067,-3487,-4625,-5207,-5215,
-4598,-3321,-2033,-1169,-775,-1285,-2469,-3043,-3549,-3537,-3113,-2253,-1501,-860,-586,-976,
-1666,-2056,-1717,-1111,-652,104,972,953,509,-19,-752,-1231,-1416,-486,505,1585,
2827,3140,2935,2399,1751,1269,798,1535,1844,2851,3460,3873,4043,3776,3032,2176,
1909,2311,3159,3842,4143,4108,4070,3155,1670,1030,1084,1717,2723,3707,4201,4228,
4220,4286,3965,3838,4050,4899,5115,5921,5578,4351,3977,3205,2665,3094,3877,5042,
5643,6770,7337,6650,5640,4324,2446,1288,617,586,933,1844,2750,2770,2395,2014,
1574,1913,1929,1751,1477,930,602,-694,-2264,-2689,-3198,-2581,-312,806,2527,3815,
4108,3449,2079,775,-413,-783,-690,-139,-135,305,629,393,417,-58,100,-50,
174,166,77,-162,-1246,-1393,-1736,-1693,-1921,-1234,-170,1308,1828,1539,1211,42,
-1022,-1396,-1840,-1531,-845,-50,243,35,77,-532,-1319,-1535,-1169,-1481,-798,-567,
-46,193,432,-73,-744,-1315,-1933,-1821,-1960,-1936,-1574,-1389,-1987,-2750,-2816,-3070,
-2592,-2353,-1574,-1061,-1458,-1377,-1690,-1890,-2071,-1385,-787,-702,-127,-212,-316,-683,
-1597,-2091,-2638,-2935,-2488,-2334,-1771,-910,-336,-120,-120,-968,-1292,-1204,-521,46,
540,606,1119,1080,1142,922,-104,35,158,648,1095,1805,1778,1246,999,509,
879,1014,1562,2087,2341,2511,1867,1068,251,397,679,370,405,903,825,852,
366,-359,-1223,-1659,-1204,-1092,-652,-123,123,312,-282,-1242,-1987,-1755,-1014,-617,
-73,-81,486,717,802,386,-579,-366,-482,-552,-1045,-1373,-1462,-1396,-1624,-1616,
-1570,-1450,-1238,-1157,-509,-532,-1535,-2438,-3194,-3182,-2588,-1886,-1219,-463,-42,463,
363,-903,-1458,-2291,-2152,-1674,-1724,-1076,-1080,-409,-162,-467,-879,-1007,-467,8,
-85,-517,-1207,-1250,-1713,-2372,-2874,-3368,-2438,-2091,-2426,-2434,-2770,-2619,-2962,-2403,
-2677,-3252,-2638,-2257,-1674,-1960,-2380,-2716,-3194,-3815,-4135,-4197,-3695,-3167,-2797,-2326,
-2611,-3641,-4278,-4486,-4274,-3950,-3607,-3641,-3337,-3059,-3051,-3275,-3437,-3487,-3028,-2538,
-2604,-2908,-2434,-1859,-1593,-1416,-1701,-1450,-606,127,687,856,1589,1466,1026,1308,
478,204,-343,328,1234,1871,2307,2789,3144,3294,2843,2334,2349,2411,3607,3896,
3973,4282,5022,5115,4548,4347,3811,3499,3433,3611,4370,4505,4266,4054,3441,3202,
3140,3410,2962,2939,2762,3437,3036,3009,3661,3587,3036,3510,3638,2866,3043,2280,
1890,1528,872,710,575,590,490,883,397,594,737,-420,-1354,-1782,-2426,-2426,
-1497,-1578,-482,-903,-1281,-1423,-1003,-2021,-2083,-2322,-1963,-1462,-1616,-1859,-2604,-2893,
-3070,-2843,-2503,-2399,-1809,-1531,-1470,-1840,-2295,-2955,-3020,-3171,-2214,-2322,-1593,-1597,
-1377,-1763,-2422,-2280,-3055,-2295,-1393,-312,0,513,598,582,301,-382,-185,-621,
559,1412,1558,1285,1304,2469,2631,2237,2010,2500,2565,1790,1960,1593,1458,1940,
2403,2646,2650,2496,2955,3148,3468,2816,2048,1543,2006,2746,2723,2426,2596,2546,
3105,3136,2712,1848,1678,2569,3325,4301,4085,4166,4683,4382,3024,3649,5188,2118,
945,3232,5825,6727,5477,3985,3726,3672,3977,4397,4725,5825,5111,3923,3425,5038,
5971,5069,4104,3310,4270,5296,5632,5898,4332,4367,5111,5485,5404,4621,4899,5535,
6118,5616,4849,3649,3290,3499,3800,4178,3356,3472,3946,4455,4386,3676,2789,2473,
2584,2388,2465,2654,2797,3688,2982,1597,640,393,806,1269,1130,289,-706,-768,
-428,-837,-2075,-2604,-2511,-2376,-2318,-2079,-2257,-2141,-2577,-3090,-4058,-4536,-4154,-3530,
-2743,-1747,-1709,-2584,-2978,-3676,-3175,-3850,-3954,-3094,-2422,-1740,-2542,-3333,-4463,-4706,
-5088,-5508,-5809,-5551,-5045,-4023,-4424,-5485,-6338,-7564,-6747,-6126,-5570,-5613,-5613,-4594,
-4845,-5169,-5011,-4961,-4644,-4644,-4895,-4486,-4417,-3780,-4259,-4806,-5277,-5292,-4910,-4656,
-4679,-4621,-4841,-4397,-4355,-4212,-4860,-5184,-4999,-5096,-4675,-4421,-4633,-4922,-4648,-4579,
-4598,-4660,-4922,-4421,-3692,-2727,-2758,-3209,-3850,-3857,-3807,-3499,-3163,-2546,-1863,-822,
-1400,-1574,-1906,-1805,-1319,-1840,-1832,-1389,-756,235,31,-633,-1076,-729,-305,-54,
208,930,1350,1875,1431,1265,1288,582,991,1447,2172,2569,2530,2488,2488,2318,
2253,1508,2064,2068,1859,2901,3090,3680,3734,3464,3746,4019,4613,4363,4289,4297,
4050,4617,4278,3811,4405,5057,4432,4124,5130,4216,4768,4559,3479,3545,3256,3151,
2557,3325,4050,4081,4054,3317,2997,2789,2465,1373,1666,1663,2303,2071,1308,1242,
513,-447,-220,532,891,1933,999,1921,1906,1555,656,-2959,-2183,-2095,-1095,1794,
-1543,-1431,193,-189,2087,1346,-1180,-1246,-1585,15,2191,3850,3283,2878,2908,2195,
818,-189,509,2287,2503,251,-2334,-4151,-5817,-5304,-2754,-968,1508,2021,1389,1312,
760,1828,2503,2519,1354,814,278,343,-660,-1088,336,883,1435,2060,590,-964,
-4833,-6307,-6403,-5651,-5308,-4270,-1231,-629,-1354,-3429,-4390,-3117,-2820,-3668,-2862,-5177,
-5346,-2044,-667,-2249,-3460,-3020,-4513,-2561,-1809,-3175,-4070,-2650,-3911,-5076,-6631,-7452,
-6153,-5007,-2789,-27,305,-2098,-3055,-2974,-3792,-4235,-5655,-7869,-6523,-2507,926,-131,
-3422,-4683,-4544,-5107,-5018,-4185,-4108,-1219,980,-39,-1431,-4131,-3776,-2739,-2646,-1643,
-748,-1088,-926,-1188,-3873,-3699,-4378,-285,2681,-1315,-120,-297,-2712,-3248,-4664,-5096,
-6774,-3881,1597,2453,1589,1744,-964,-3580,-3275,-5277,-5447,-4664,-1882,3248,1308,802,
2056,-1157,-3259,-2827,-2685,-953,2052,3985,4961,1994,-1076,802,123,-336,922,2164,
3105,3792,4930,3584,-243,-2095,-2102,-1655,-1119,3151,3927,4139,5913,3375,1605,-413,
-1169,-644,995,3715,5138,5925,4243,3881,868,-405,-613,679,3479,5362,6693,3043,
1894,2557,1296,440,-158,1574,4301,5389,7071,7117,3850,1501,-262,-85,822,2095,
3958,6604,6407,6060,3159,-228,-112,-293,744,1315,2295,3333,4050,4054,1825,-756,
-1304,-1524,93,1759,2689,3599,4201,3560,1744,-555,-1794,-143,972,3383,4097,4166,
3942,3144,1983,147,-459,228,1909,3830,6284,6041,4644,3873,2519,444,-895,-166,
1925,4062,5647,5991,4652,3067,212,-1470,-1153,208,2777,4066,5350,5092,3329,451,
-702,-1628,-1759,139,1744,2847,4019,3356,1902,-490,-2854,-3275,-2820,-147,2233,4440,
4775,3294,2399,212,-2600,-2766,-1767,-474,2203,3043,3132,1728,81,-1315,-3931,-4390,
-2237,-521,1948,2203,825,926,-436,-3711,-6430,-5107,-4459,-2395,-895,-258,2141,-2407,
-1481,-2735,-4799,-5045,-3865,-193,1427,687,-1157,-3749,-4872,-5663,-5952,-6268,-5524,478,
3896,1485,-4648,-4648,-2033,-3699,-3476,-2650,-285,1659,1840,1547,810,-3248,-5620,-5439,
-4220,-3283,-2318,609,2156,613,212,-1223,-3067,-3082,-2719,320,2515,4332,5555,3892,
1134,-46,-316,-525,822,3175,4648,4910,4768,4054,2770,1377,845,1636,3259,5732,
6534,7136,6423,5258,4702,2596,1582,3109,4991,7186,8023,7935,6747,4343,3337,2430,
1018,802,1987,4359,5867,5358,4154,1146,401,-251,-320,-567,571,2017,2577,2785,
62,-3449,-4359,-4559,-3560,-2770,-1879,-737,-999,-1443,-3074,-5840,-7410,-6342,-5219,-3676,
-3333,-3020,-2997,-4035,-4968,-7545,-8664,-8938,-7738,-5296,-3746,-3476,-3564,-4170,-4937,-6750,
-7167,-6997,-6465,-4517,-2380,-2789,-4282,-4513,-5258,-5512,-6446,-6172,-3950,-2766,-613,-802,
-2145,-3379,-2662,-2361,-3067,-3530,-1832,-4,440,1624,521,-2156,-3217,-3634,-2928,-1690,
-1034,1420,2426,2160,1458,-633,-2276,-2762,-1339,494,2195,2299,2372,2268,1130,-498,
-1539,-1450,-960,721,1697,3124,2542,1558,1072,467,-208,-617,949,2415,4741,5180,
3607,2218,640,-432,-332,-906,-258,1960,4166,5578,4617,2912,1281,397,204,1084,
1875,2712,3888,4702,4166,2831,1022,77,629,1902,2951,3622,3692,3398,2804,1211,
-683,-1466,-309,1123,2025,2500,2523,2654,1547,833,-756,-1223,-262,1381,3275,4324,
4556,4262,3503,2033,393,-27,-46,1551,2989,3341,3495,3059,2287,1670,733,1358,
1666,2820,4964,4556,4108,3221,1963,1859,1184,2507,3607,5339,6851,7105,7175,6199,
4737,4131,4313,4991,6126,6943,7144,7699,6858,6126,5335,4529,4343,5238,6496,7433,
8413,9235,8444,7402,6426,5462,5084,5431,6716,7742,7885,7433,6438,5111,3294,2345,
2592,3657,5508,6110,6060,6087,4980,4004,3298,2465,3533,4498,5003,5192,4351,3464,
1933,671,239,216,891,1867,2893,3314,2700,972,-1624,-3576,-5362,-5138,-4721,-3919,
-2592,-1840,-2060,-2854,-3514,-4748,-4795,-4455,-3815,-3190,-2469,-3043,-3854,-4999,-6739,-7325,
-6527,-4444,-2924,-1196,-683,-1543,-2797,-4347,-5902,-6747,-6862,-6087,-4405,-3368,-2527,-2453,
-3182,-4031,-4324,-4725,-4305,-3695,-3047,-2546,-2353,-2523,-2932,-3803,-4540,-4027,-3506,-2465,
-1585,-1798,-2291,-2812,-3097,-3611,-3803,-3572,-2395,-1458,-729,-1107,-1566,-2588,-3433,-4131,
-4336,-3776,-3078,-2210,-2696,-3144,-3580,-4355,-4066,-4513,-4116,-3537,-2997,-2584,-2476,-2901,
-3630,-4764,-4837,-4652,-4791,-4247,-3533,-2500,-2442,-2349,-2449,-3510,-3344,-3854,-3726,-3661,
-4046,-3761,-3128,-3121,-2773,-3024,-2793,-2577,-2943,-3148,-3908,-3692,-3665,-3136,-2473,-2665,
-3140,-3055,-2966,-3344,-3595,-3213,-3032,-2492,-2087,-2430,-2554,-3834,-3591,-3429,-3433,-2966,
-3020,-2349,-1879,-2519,-3113,-3896,-4000,-4436,-3854,-3263,-3005,-2449,-2284,-2446,-2538,-3580,
-3483,-3198,-2388,-941,-721,-752,-756,-1173,-1377,-1693,-1682,-1227,-293,1026,1632,1423,
571,-482,-891,-1427,-1003,-528,123,852,1150,1196,598,-116,-945,-509,-332,-62,
1288,2257,2041,1755,771,-852,-1416,-1578,-486,733,1273,2361,2789,1636,1146,652,
185,598,1616,2619,3661,3711,3175,2160,1200,540,363,1327,2179,3279,3410,3819,
3229,2060,1339,876,903,1207,1736,2199,1794,1099,779,301,15,-247,231,968,
1774,2484,2430,1095,27,-1416,-1925,-1095,170,1736,2257,2677,2700,2017,899,-328,
-517,-760,147,1068,1408,444,-35,-633,-1408,-2326,-2743,-2561,-2276,-1643,-1038,-1123,
-1466,-1909,-2523,-3059,-2700,-2365,-1011,-590,-606,-521,-945,-1130,-1605,-1188,-463,177,
660,1018,1246,598,46,-521,-1393,-1393,-621,-50,239,579,112,-397,-906,-1605,
-2083,-2060,-1825,-1744,-1288,-1663,-1211,-1489,-1921,-1898,-1512,-1049,-532,351,231,-77,
-293,-964,-1366,-1636,-81,964,791,204,463,984,663,521,-193,-320,-613,-887,
-1034,-1304,-1747,-1589,-949,-328,-563,-1396,-1994,-2858,-2727,-1848,-1724,-2708,-2959,-2226,
-1751,-1655,-1543,-1458,-1555,-1389,-1180,-1153,-1207,-876,-864,-729,-386,251,378,-39,
46,-432,-525,-494,-289,-366,-471,-378,-312,243,536,262,-189,-123,-73,89,
-359,-687,-328,212,15,-490,-1180,-1153,-771,-621,-825,-2206,-2959,-2515,-1925,-1366,
-1624,-1801,-1578,-1358,-1875,-2507,-2561,-1867,-1798,-1246,-768,-957,-1288,-1315,-714,42,
100,-594,-582,50,1095,1454,1038,1107,1258,1821,2260,2496,2442,2862,3676,4004,
3965,4058,4459,4768,4725,4139,3815,3611,3348,4000,4590,4278,4112,4054,4154,4972,
4613,4721,4675,5393,6222,5998,5524,5439,5809,5971,5458,4610,4193,4120,4421,5528,
5246,4289,4170,4548,5443,5732,4999,3919,3452,3306,3927,3545,2677,2831,3105,3869,
3368,3425,3584,3580,3360,1994,984,609,1041,2133,2527,2901,3151,3364,3773,3638,
3205,2870,2484,2588,2600,2939,2662,2561,2685,3333,3429,2723,3101,3638,3830,4147,
3433,2048,964,1477,2141,2276,2492,2395,2962,3746,3665,2280,1882,1952,2172,2237,
2195,2422,3067,3792,3410,3263,2299,2584,3163,2901,2172,1308,1304,1909,2253,1234,
926,756,644,1666,2152,2068,1304,609,239,181,-397,-447,-405,-282,-262,170,
31,31,174,123,-123,-316,-216,-289,166,482,216,-370,-980,-1458,-1585,-1747,
-2060,-2453,-2492,-2403,-3063,-3495,-2758,-1443,-1150,-1601,-1821,-2303,-2199,-1354,-1578,-2696,
-3213,-3259,-2824,-2781,-2993,-3209,-3483,-2920,-2731,-2773,-3352,-3514,-3082,-2515,-2048,-2584,
-2797,-2777,-3298,-3105,-3113,-3356,-3634,-3815,-3344,-2708,-2635,-3198,-3036,-2534,-2739,-3194,
-2989,-2260,-1624,-1609,-2218,-2812,-2712,-2542,-2353,-2496,-2573,-2145,-1477,-791,-945,-987,
-987,-1038,-609,-1281,-2214,-910,-359,42,822,1065,860,19,81,-374,-852,-879,
-154,590,926,775,143,23,-8,382,378,104,-397,544,930,1497,1454,1038,
1520,1412,1666,1126,536,528,1061,1470,1439,945,687,1103,2137,2604,2569,2538,
2349,2746,2716,2268,1852,2168,2677,3784,3321,1898,1666,1400,2079,1574,1088,883,
1269,2098,2588,2164,1350,768,409,744,1231,1227,1215,1539,1863,1238,937,459,
648,764,999,903,1153,1639,2083,2068,1396,-85,-933,-737,-370,-764,-656,39,
621,876,532,-428,-1065,-339,517,748,189,-139,-189,621,216,-301,-579,-949,
359,1107,1281,633,-166,-204,-135,-498,-1701,-1200,-945,39,-46,-787,-1605,-1265,
-390,-409,-131,-729,-887,-305,525,1080,208,-598,-505,-35,85,-451,-625,436,
1520,1543,482,525,752,1393,1852,652,-166,-860,-868,-486,-899,-1018,-1940,-2114,
-1400,-717,-733,-1134,-58,625,1150,270,-845,-1728,-1416,-656,-644,-648,-876,-625,
-266,-332,-1014,-1736,-2060,-2052,-1169,-212,-1196,-945,-621,-1234,-1431,-1767,-2195,-1551,
-498,-694,-837,-1566,-1115,-860,-714,-1439,-1639,-540,849,1489,729,320,-382,297,
636,85,216,81,420,860,1111,-42,-683,-440,-235,424,177,15,-147,4,
548,-58,-1535,-2573,-1909,447,-73,-2442,-1072,243,737,-174,-1049,-2434,-2669,-2029,
-1049,-382,216,640,-301,-143,-744,-2650,-3595,-2878,-1466,-174,706,1134,289,-517,
-636,-1524,-2677,-3591,-2349,-1597,-964,-1026,-725,-1134,-2457,-2584,-2245,-2519,-3051,-1956,
-1246,-2056,-2959,-4100,-5377,-6546,-6685,-6696,-5705,-2569,-976,-729,-1234,-2581,-3938,-5026,
-5366,-5964,-6018,-5505,-3036,-1990,-2650,-3445,-4513,-4378,-4764,-4162,-3314,-3371,-3256,-2365,
-2766,-4640,-6353,-6407,-5489,-4502,-2746,-1663,-1531,-93,814,297,-1825,-3495,-3275,-2307,
-2446,-1339,174,123,652,552,-401,-814,-648,-89,949,906,771,1570,1327,-216,
-1562,-1832,-2206,-1643,-397,-409,-567,-455,139,-494,-1670,-2002,-1906,-1790,-208,1095,
2260,2102,2122,2577,1497,1516,1786,2920,3425,4228,5273,5871,5470,6145,5265,4467,
3668,2766,3557,2334,3051,3302,3445,2746,3564,4220,4733,3838,4004,5724,5265,4656,
3757,2249,1369,1354,1512,2311,3510,5327,6569,6311,4895,4579,4463,4625,5042,5466,
5489,5323,5632,6600,6068,5130,5416,5107,5261,5138,5315,4964,3688,3132,2847,1693,
1767,2338,2835,2812,3364,3410,2858,2735,2349,1493,-733,-1416,-1026,289,8,-62,
1516,1227,1161,1300,339,-806,-976,235,1057,-582,-1400,-1053,-1308,-2341,-2592,-3070,
-1882,-883,-143,266,-1404,-2862,-4023,-4513,-4232,-3981,-4274,-3981,-2993,-2037,-1786,-2569,
-3861,-3703,-3665,-4748,-4775,-4521,-3946,-3815,-3722,-4343,-5246,-5404,-4768,-4471,-4278,-4521,
-4085,-4108,-5238,-5597,-5748,-6006,-5778,-4664,-4667,-4829,-5022,-5296,-6033,-6889,-7325,-7769,
-7213,-5983,-3433,-1609,-1917,-2469,-2866,-3460,-3738,-4077,-3703,-3364,-3086,-2060,-1339,-2253,
-2893,-2908,-3040,-3487,-3468,-2233,-1115,-436,-517,-1018,-2160,-2511,-1585,-1474,-1423,-949,
440,1065,933,401,266,-856,-1200,-528,-262,343,1018,1466,1331,1084,243,-370,
-463,-305,933,2068,2646,2993,2357,1774,494,-96,228,1076,2156,3094,4039,3472,
2827,2538,1366,756,922,1373,2446,2978,3464,2858,1713,1350,1400,1431,914,1566,
2534,2330,2002,1971,1366,764,409,602,1612,2696,3553,4563,5061,3769,2932,1960,
2041,1547,2122,2739,3148,3259,3973,3719,2118,1917,1462,1288,1882,2446,2561,2646,
2642,2635,1979,1389,1454,1825,2118,2974,3028,3205,2631,1516,1014,58,258,741,
1416,2199,2025,2068,2152,1516,598,486,62,201,957,2353,1763,1940,1512,806,
305,85,428,471,1107,1697,1967,1103,-312,-1281,-1597,-937,-420,-93,972,910,
941,378,-1014,-2538,-3043,-3576,-3815,-2704,-1690,-687,-93,-1076,-1277,-1531,-2368,-1597,
-1420,-914,-417,-459,-752,-517,-1123,-1014,-1068,-883,-154,239,1273,1936,1339,613,
224,-69,-293,-181,-23,247,633,779,262,-467,-837,-1126,-417,85,532,706,
-143,-629,-1485,-2098,-2075,-1312,-1130,-494,-189,517,822,663,285,-193,-768,-887,
-386,-679,-945,-467,-201,-235,-802,-1007,-1300,-2002,-1921,-1836,-1952,-2037,-1925,-2125,
-2816,-3070,-2685,-1747,-1396,-170,-409,-1693,-3738,-5022,-5412,-5508,-4540,-3321,-1813,-660,
135,-293,-1678,-2735,-2341,-2446,-2754,-4093,-5015,-5061,-4046,-2885,-1840,-1493,-991,-386,
-459,201,-675,-1288,-1925,-2816,-4019,-4243,-3981,-3568,-1609,-251,85,316,972,957,
-135,-1049,-1720,-2264,-1898,-1944,-1624,-1786,-2125,-2191,-2087,-1936,-1593,-1342,-953,-46,
559,274,139,-413,-363,228,521,1246,1269,1543,1844,1474,1890,1389,1126,2118,
2295,2064,2322,2858,3144,3483,4228,3911,2827,2777,2507,1717,1431,1150,1844,1632,
860,505,440,687,1832,2565,2577,2014,1308,1643,1454,1261,2095,2546,2550,2461,
1624,1381,1285,1620,2014,2260,2276,2442,1655,764,-19,-933,-1072,-1589,-555,984,
2426,3371,2982,2835,2299,2376,1940,1558,1396,1825,2920,3911,3688,3209,3425,3379,
2530,2689,2581,2546,3209,3769,2739,2149,2334,1609,1690,1150,1805,2017,1767,1659,
1219,390,-467,-687,-949,-1088,-683,243,644,1065,667,23,-386,150,451,1416,
2507,3101,3009,2534,1342,-339,-1142,-1705,-2118,-1339,297,1014,1693,1832,1420,868,
339,50,-185,-27,150,748,729,351,316,-660,-1157,-1674,-1539,-752,-262,355,
656,-339,-1242,-1053,-1111,-1227,-1751,-2365,-1315,-1045,-972,-1466,-1987,-1936,-2476,-2330,
-1335,-663,-876,73,895,818,-501,-2033,-1825,-710,494,463,147,-174,-752,-1061,
-2095,-2264,-2461,-2060,-887,-378,-370,-459,-100,-220,482,1366,2214,2955,4378,5138,
4629,4914,4143,4185,4305,4891,5917,6345,7175,7283,6531,6160,5281,4521,4814,4324,
4459,4995,5886,7213,7294,7044,6446,5925,5385,4895,5867,5605,4498,3958,3738,3726,
3286,1744,1346,999,1080,486,640,366,609,-332,-1142,-1717,-3429,-3927,-3310,-3580,
-4613,-4953,-6176,-7364,-7942,-8004,-7676,-6916,-6075,-4868,-4910,-4918,-4791,-5261,-5489,-5447,
-4721,-4575,-4027,-4718,-4224,-4043,-4205,-3692,-3958,-4239,-3950,-3476,-3456,-3695,-3425,-3564,
-4104,-4756,-4895,-5528,-6006,-6133,-6230,-6723,-6592,-6812,-7229,-7641,-8656,-9346,-9138,-8926,
-8467,-8347,-8116,-8845,-8656,-8521,-8887,-7572,-6230,-5200,-4656,-3865,-4397,-4930,-5458,-4922,
-4143,-3842,-3097,-3163,-3121,-3067,-2878,-2314,-2638,-2870,-2600,-1273,-193,278,1292,1443,
2021,297,964,1659,1508,922,112,228,-1150,-590,-671,-2137,-2438,-3001,-3032,-1238,
528,760,-1315,-1254,-741,-363,96,-174,-609,-255,852,1385,-285,-401,212,-363,
1072,2955,3078,2712,2299,2392,2932,2446,1821,1250,2411,3402,3514,3742,3491,4972,
4243,3159,4043,4386,4914,6797,6820,6426,5975,5998,5717,4162,3942,3576,3742,5211,
6214,6268,6376,6018,6006,5493,5508,6168,6353,6689,5821,4035,3800,3564,3992,4799,
5508,6585,7491,7927,7634,6905,6376,5852,5532,6052,6419,6465,6631,7626,7113,4293,
3580,3356,3703,3321,3668,4567,3665,2905,1867,320,8,525,1508,2195,3101,3892,
2935,1929,1011,1018,1142,1782,1717,2106,2704,3252,3962,3684,2546,1246,328,170,
1416,1798,2681,2330,1998,2025,2608,2299,1740,2137,2492,2496,2959,2071,548,-201,
-467,-972,-2673,-3314,-2777,-2561,-2226,-1987,-2831,-4154,-4517,-4525,-5377,-6654,-6781,-6770,
-5331,-4529,-5169,-6025,-7148,-5825,-5805,-5582,-5628,-6446,-6916,-7371,-7383,-7433,-7152,-6558,
-6727,-6573,-5894,-5450,-4702,-4205,-3846,-4243,-4027,-3449,-2303,-2075,-2014,-1821,-2176,-1844,
-1651,-1909,-1963,-2658,-2781,-2658,-2604,-1790,-1593,-1389,-1458,-1458,-1998,-2588,-2384,-2349,
-2673,-2665,-2839,-2908,-2959,-2156,-2646,-3252,-4120,-4729,-4478,-4401,-4806,-4100,-2750,-3279,
-3545,-3819,-4031,-4309,-3703,-3873,-4297,-4652,-4764,-4201,-3915,-3576,-2596,-2615,-2264,-1258,
-1917,-2635,-3271,-2685,-2284,-2152,-2827,-3402,-3495,-3074,-2669,-2449,-1979,-1933,-1921,-1258,
-891,-1740,-2546,-2735,-2615,-2326,-2530,-2719,-2314,-1736,-370,729,895,498,617,204,
-112,-343,-293,-301,-270,1447,1871,1285,143,-625,85,667,2172,2264,1852,1389,
258,933,2125,1813,984,598,1782,3236,4135,4181,3719,3449,1717,1315,1030,903,
1296,1983,2523,2835,2739,2330,2731,2812,2434,2866,3286,2631,1759,2457,2932,2901,
3051,3398,3884,3973,4127,3761,3653,3815,4004,3869,2735,3209,4394,4895,5447,4760,
3229,3321,2581,2916,3317,3884,3896,3784,3915,4135,3977,3302,3090,2164,2129,2172,
2453,3252,3410,2669,1855,1821,2145,1751,1285,1157,999,1624,2002,2353,1863,1481,
1740,1952,2214,2237,2469,2812,2530,1636,2303,3078,3001,2905,2538,2793,2986,2446,
1736,552,-1227,-2033,-1740,-1339,-879,135,895,802,1138,752,1261,1524,910,999,
501,336,953,891,698,-482,-12,289,941,1944,1269,1558,1022,-397,-899,-926,
-760,-941,-532,505,957,1246,1663,1585,957,-964,-2176,-1979,-2095,-2064,-2939,-2785,
-1971,-1470,-1944,-2507,-2866,-2596,-1524,-833,-328,-1049,-1790,-2874,-3622,-3441,-2619,-2083,
-748,274,409,594,-1474,-3526,-5319,-6932,-7082,-6183,-3464,139,3383,4644,3749,933,
-2654,-4860,-6183,-7113,-5894,-3036,-420,675,135,-2010,-3950,-4887,-5366,-5493,-5694,-3649,
-1138,104,-85,-2168,-3877,-5042,-5778,-5786,-5724,-4162,-1832,-1493,-3020,-4278,-5539,-7094,
-7996,-6770,-5721,-3205,-1038,-339,-1720,-4455,-5840,-6789,-5423,-4046,-1207,351,613,625,
-1065,-3186,-4070,-4799,-5798,-6172,-4043,-1493,-262,-1238,-3599,-5142,-4876,-4899,-4640,-3981,
-2534,-181,930,31,-1053,-1601,-1898,-1987,-2029,-2326,-675,652,1331,154,-2854,-4498,
-4841,-3151,-1963,-490,1435,3325,4467,3773,1551,-741,-1281,-517,366,1373,2152,2260,
2638,2014,517,-112,-606,-208,1068,2766,4525,5651,4957,4891,4023,2719,1902,1593,
2781,5454,7024,6631,5111,3857,3283,3082,2662,1963,2893,5030,6781,6835,5358,3151,
2596,2507,1724,1512,3337,7013,8764,8810,7155,4737,4035,3668,3136,3028,4266,5925,
7715,7499,6974,6299,4301,3653,4027,5501,6720,8344,7858,7036,5435,3977,3398,2658,
2820,4378,6006,7194,7287,6276,4880,3078,2276,1593,1855,3171,5975,8320,7510,5906,
3911,2947,2326,1539,1774,3722,5991,6858,5987,4586,2685,1620,910,-39,-806,197,
3090,4698,3595,1913,-58,-544,-50,744,644,748,1682,1562,733,-517,-2291,-3545,
-3090,-2584,-1917,-498,-463,363,96,-953,-2808,-5234,-4656,-3379,-1547,-613,-667,-1161,
-2253,-3414,-5130,-6372,-6191,-4451,-2276,35,455,-220,-1092,-2179,-2519,-2716,-2592,-1574,
509,1863,1825,328,-1639,-3132,-3584,-3410,-2962,-2122,-760,856,1076,127,-1636,-3128,
-3209,-2106,-771,-42,1014,1524,1647,1512,390,-1555,-2716,-2253,-1038,289,1331,1582,
1231,1184,-104,-779,-1385,-1593,-336,960,1979,2712,2264,1740,1153,366,120,73,
949,2608,3530,3425,1960,498,-748,-1273,-953,262,1369,2395,3186,2662,1323,860,
339,189,239,-239,849,1902,3040,3178,1504,-255,-1832,-1562,-567,35,648,1690,
2677,2959,1231,-1123,-1755,-1393,-482,-31,343,814,633,733,-116,-1273,-2388,-2345,
-1582,-374,1022,737,424,289,174,-517,-702,-764,-297,1277,2469,2368,1323,706,
-428,-1223,-1304,-1165,112,1659,2893,3433,2546,1026,-193,-208,208,748,1095,1759,
2773,3337,3094,2935,2222,1967,1385,1585,2955,3526,3259,2577,2021,1416,1466,1562,
1524,1940,1952,2989,3001,1998,1454,1227,1647,1393,1038,1207,1068,1747,1674,1520,
1373,933,343,-15,845,1207,2253,2446,2168,1497,1304,968,494,185,-440,-690,
-1204,-964,-1003,-1755,-2419,-2962,-2762,-1979,-1277,-1107,-552,-733,-1049,-1088,-1242,-1292,
-1450,-2172,-1535,-204,1038,1150,756,204,-305,-1211,-1794,-1420,-841,478,1408,1250,
544,-474,-891,-1177,-1323,-1373,-1879,-1678,-1886,-1354,-1786,-2183,-2245,-2434,-2361,-2700,
-1821,-1551,-1165,-1501,-2380,-3132,-3398,-2812,-2299,-1898,-1636,-1771,-1242,-1408,-1709,-899,
-1068,-1524,-1809,-2129,-2546,-3136,-3483,-3989,-3622,-3776,-3263,-3329,-3607,-2527,-2608,-3290,
-3892,-4494,-3869,-4058,-4833,-4694,-4401,-4016,-3221,-2978,-3684,-4764,-4675,-4741,-4864,-4486,
-4679,-4428,-4297,-3395,-3622,-4687,-5466,-5400,-4185,-4178,-4706,-4498,-4093,-3545,-3410,-3375,
-3653,-4397,-4293,-3811,-3294,-2615,-2469,-1990,-1366,-1018,-1416,-1092,-879,-1180,-899,-872,
-1238,-864,-702,-1041,-2102,-2021,-1666,-1655,-1115,-613,-818,-258,-177,-640,-837,-883,
-960,-1331,-822,-382,-636,-1165,-1072,-1774,-1038,-1157,-1747,-868,-320,-174,177,552,
-158,-77,-208,-120,-652,-1520,-987,-413,-189,-139,-42,-177,-285,-432,-301,-243,
143,1018,1188,1126,1277,208,1041,2110,2527,3344,3842,4043,4340,3950,3263,2511,
2511,2959,2770,2739,3283,3256,3449,3167,2438,2179,1979,1994,891,706,822,744,
613,312,-170,-1636,-2129,-2253,-1801,-1238,-1273,-1242,-1138,-1385,-2133,-2604,-3113,-3715,
-2889,-2746,-2137,-1582,-1682,-2511,-3086,-3113,-2993,-2210,-1705,-1115,-679,-1138,-2168,-2970,
-3495,-3861,-3699,-3279,-2557,-1443,-1288,-2345,-3533,-3857,-4127,-4378,-3425,-2473,-1651,-1142,
-795,-1416,-1913,-2476,-2889,-2395,-1377,-1026,478,683,837,347,-1300,-1732,-1227,-625,
617,667,849,1269,1396,1049,760,-100,35,1234,2214,3082,3155,2777,2164,2075,
2430,2523,2422,2989,3545,4822,5150,4853,3626,2673,2492,3178,3348,4394,5107,5192,
5134,4945,4097,3341,2847,2982,2685,3884,5076,5532,5277,5092,4046,3483,3028,2692,
2600,3009,3618,3888,3499,2523,1080,-447,-532,428,1014,1612,1890,1909,1720,1003,
563,19,467,980,1366,795,586,933,-15,-131,39,-810,-1095,-879,-143,85,
798,694,343,-189,-123,-714,-409,-1053,-710,968,1138,1080,231,-432,-324,-347,
-424,-231,-12,652,463,-4,-787,-2561,-2797,-2064,-1404,-2384,-2021,108,1454,1782,
1173,-409,-1339,-972,197,1720,1485,1038,1720,262,-667,-1585,-2222,-1431,-1435,-594,
-802,-1130,-2330,-2696,-2665,-2442,-2102,-2716,-2307,-1288,-1346,-721,-849,-833,-1354,-1852,
-717,436,567,1859,2392,2785,2172,1169,185,-143,563,1906,1269,721,640,829,
1072,208,-613,444,525,359,872,841,2203,2515,3097,2222,1709,2338,3279,3672,
2851,2276,1913,1393,883,139,-224,-1038,-636,-737,-305,652,-201,-609,-312,-555,
-2172,-1389,-324,783,66,-289,-683,-2091,-4127,-2615,-1111,-2596,-3290,-3861,-2889,-2071,
-987,-2511,-2260,-1944,-2843,-1146,-980,-1643,-1369,-864,1848,1319,-1099,-1192,-285,201,
-694,-513,-876,-1720,-1801,-1774,-2368,-3530,-2700,-2203,-3298,-1967,-3067,-2322,-2245,-2376,
-2268,-1825,-2195,-2033,-1917,-752,-1443,-1678,-1717,-2870,-2114,-2071,-2326,-2511,-355,-949,
-860,-1265,-1393,-1219,-598,8,23,197,509,62,1026,1292,2511,2719,2569,3657,
3699,4100,4077,4475,4228,4351,4961,4367,4247,5196,4378,5578,6380,6893,7572,8479,
7969,7607,6970,6110,7121,5778,5123,5231,4494,5246,5088,4945,4760,4355,5234,5265,
5771,4964,4201,4031,3742,3989,4270,5011,5724,6465,6330,5913,5728,4772,5308,5547,
4328,3275,2820,2341,2793,2365,2665,2604,2442,2851,2947,3557,3460,3290,2912,2581,
2692,2488,2469,2021,2110,1998,2071,1678,1207,1011,552,42,-737,-1296,-1323,-336,
39,58,625,467,895,679,633,-54,135,791,976,555,-494,-876,-1369,-386,
-845,-312,104,158,1130,339,-987,-1801,-2511,-2827,-2716,-1933,-1072,-1238,-1470,-1138,
-802,-791,-1308,-1315,-1242,-1427,-1786,-1485,-1933,-2083,-2449,-2847,-3155,-2168,-1404,-694,
-914,-783,-1408,-2191,-2152,-3121,-3896,-3942,-3753,-3013,-3005,-2970,-3302,-3560,-4552,-4679,
-5115,-6176,-6388,-6145,-6083,-6785,-7152,-7329,-7638,-7545,-6951,-6299,-5659,-5840,-5250,-5454,
-5470,-5616,-6318,-6234,-5817,-5261,-4891,-3742,-3711,-3834,-3773,-4019,-4293,-4795,-4610,-4772,
-3884,-3028,-2943,-2962,-3163,-3364,-3055,-3302,-3591,-3283,-2264,-1879,-2241,-2789,-2874,-2750,
-3016,-2723,-2403,-1697,-2006,-2156,-2469,-2851,-3557,-3649,-3094,-2341,-2203,-1593,-1119,-714,
-679,-1150,-1362,-1960,-1825,-1555,-644,339,339,478,54,-683,-945,-278,-27,-35,
-405,-926,-471,-1177,-613,397,-239,-278,-818,-1007,-316,285,-270,-15,-725,-914,
-575,-270,374,1215,1967,2978,3449,2908,3070,1639,868,933,602,868,953,1790,
2129,1886,1400,671,451,918,1690,1967,1867,1759,1535,1292,112,-756,-1107,-1049,
-513,320,1157,1373,1234,1335,1381,1107,1593,1994,3016,3094,3090,2368,1709,1998,
1045,54,289,660,1030,2307,3028,3055,2276,1030,1335,964,1223,1400,1366,829,
1454,1242,1157,1281,864,1018,714,563,806,606,-347,-1508,-1582,-1805,-1585,-1666,
-1246,-351,-451,-413,-679,-1092,-671,-883,-899,-181,594,1427,1740,1501,339,285,
-89,31,-455,-621,-841,-31,822,1369,582,393,27,436,509,-174,204,158,
575,270,-486,-1431,-1061,-586,-31,23,108,135,509,764,162,224,-420,-1369,
-1497,-980,-582,-474,347,1088,1489,2014,2241,1786,1497,1474,1339,1312,1535,1045,
1177,1161,1358,1477,1485,1215,1547,1979,1543,802,120,498,-69,-262,-189,-174,
258,1516,2149,2469,2754,2581,2611,2881,2843,2569,2187,3067,4374,5003,5080,4289,
3935,3803,4062,4178,4664,4914,5354,5339,4760,4432,3719,4097,4178,4004,4961,4768,
4745,4313,3256,3016,2249,2434,2982,3136,3429,3584,3996,4066,4004,3225,2095,2442,
2133,2569,2870,2982,2565,2160,2858,2739,2600,2176,1651,1632,1967,1863,1381,768,
-548,-783,-270,-274,-23,-108,58,0,-270,-417,-721,-1481,-1990,-1477,-602,378,
1258,1520,945,228,-953,-2083,-1578,-1296,-617,278,463,305,166,-563,-768,-795,
12,1385,2033,2723,2168,1416,370,-181,-1003,-972,-220,-266,1014,806,540,73,
-660,-1300,-1744,-1497,-1902,-2017,-1462,-1670,-1184,-879,-1327,-2299,-3630,-3568,-2839,-1231,
548,1408,1335,-575,-1886,-2068,-2284,-976,463,2287,3406,2257,440,-1034,-2781,-3495,
-1948,228,2507,2847,1612,-1346,-4509,-6627,-6534,-5732,-4517,-2002,77,2912,2874,555,
-1940,-3800,-3823,-3105,-1840,-833,-174,633,1998,1014,-1404,-3711,-3977,-3221,-2075,-687,
177,841,548,-933,-3117,-5200,-6087,-5643,-2959,-764,316,899,-193,-2195,-5246,-7939,
-9535,-8583,-6160,-3352,-841,-1184,-3414,-5381,-6970,-7900,-8278,-7422,-4556,-1886,-89,-154,
-1242,-3503,-4988,-5373,-4629,-2631,-906,1682,2773,1481,-1192,-3800,-4016,-3526,-2253,-1014,
694,2176,2920,2955,1041,-1952,-4367,-3167,-1369,-35,1003,2365,2920,1836,567,-910,
-1755,-1790,-717,1886,3796,3873,3888,3491,2041,841,185,1273,2731,5042,7491,7557,
6318,4394,3533,1848,355,289,2507,5381,7179,7213,5883,3634,1420,625,1327,1697,
2449,4370,6180,5362,3306,1123,845,1196,1454,3090,4575,6006,6276,5505,3495,694,
-1481,-1558,-201,1227,2538,4586,6180,5794,3757,1084,-829,-1231,-69,2237,3414,2808,
2125,1944,1632,-293,-899,73,1875,3638,5011,5566,4058,2565,694,-748,-2226,-2623,
-571,3128,5389,4671,3097,1555,309,-1396,-1520,-1543,-1346,-185,2168,3244,1474,-798,
-1693,-1798,-1454,-471,806,1840,2349,1693,31,-1327,-2500,-2075,-478,1030,1898,3182,
4397,4085,2669,42,-1740,-2901,-2986,-1474,706,2237,3209,3402,1933,27,-1840,-2245,
-1647,-1705,-702,629,852,-143,-1007,-1366,-1855,-2650,-1848,1234,3888,4876,4336,2839,
972,-1944,-2372,-2901,-2160,285,2442,4320,3167,1555,278,-501,-482,-930,-594,1265,
2588,2824,1933,914,-444,-1061,-467,440,933,1632,2843,2110,409,-2982,-4941,-5929,
-5771,-3753,-2187,-771,255,1427,721,-544,-2619,-3981,-3904,-2025,-818,420,1084,879,
-293,-2399,-3406,-3425,-2191,-270,1821,1948,231,-1088,-2523,-4532,-6982,-7541,-5686,-3140,
-606,386,417,-748,-2847,-4154,-5906,-6380,-5937,-3715,-945,-143,-332,-1994,-3522,-3719,
-3113,-2272,-1396,-1354,-1231,-675,-1300,-2195,-2746,-3171,-2835,-2561,-1840,120,1740,3286,
3896,2970,513,-2322,-3707,-4016,-3919,-3738,-2415,-1265,-1200,-2079,-3144,-3981,-4837,-4964,
-4378,-4340,-3969,-3456,-3491,-4058,-4748,-5292,-4154,-2592,-1288,-197,62,-93,-1146,-2905,
-4737,-5948,-6133,-4787,-2928,-1624,-833,-2068,-3190,-3553,-4289,-4802,-4282,-2966,-2006,-883,
-498,-528,-1095,-1701,-1963,-2029,-964,-31,806,2615,3240,2974,1057,-1219,-2484,-2326,
-1219,231,1809,3005,3958,3892,1732,-436,-1508,-1219,-127,336,756,1369,1474,1447,
868,-127,-1173,-382,1447,1890,2388,2075,899,-170,-598,-906,-282,1369,2824,4000,
3310,2426,2222,1720,1566,1323,864,1659,2881,4108,4683,3865,3090,2322,1790,2068,
2449,2851,4023,5497,6014,5026,3645,2557,2388,3063,3719,4536,4953,5898,6889,6145,
4633,2997,2480,3321,4397,5466,5539,5728,6064,5944,4957,3965,3248,4478,5493,5670,
5080,4494,4664,4170,3344,2044,1813,2473,4097,4583,4494,3591,2461,2172,1296,-19,
-675,104,1339,2492,2372,2156,1157,-116,-1053,-1798,-2465,-2349,-2002,-1801,-1836,-2831,
-3634,-4143,-4575,-4548,-4116,-3854,-4621,-4243,-3753,-3553,-5184,-7256,-7858,-8074,-7155,-5836,
-5416,-4224,-3020,-3495,-4016,-5346,-5952,-5188,-3699,-2503,-2118,-2164,-1740,-1547,-2357,-3437,
-3599,-2534,-1593,-4,563,185,-27,-1003,-1886,-2338,-2746,-1863,216,1790,2407,2785,
1890,845,243,23,235,370,698,1034,2064,1821,1076,120,-517,-756,-177,62,
879,752,1319,1477,204,-710,-1582,-906,174,706,972,1894,1979,1643,521,-1416,
-2222,-2935,-2349,-1103,-1142,-1053,-1068,-1161,-1381,-2692,-3159,-2893,-1805,-625,-1119,-1670,
-1979,-2060,-2021,-3009,-3927,-4517,-3094,-2044,-1238,-1153,-1489,-2129,-2820,-3259,-3630,-3919,
-3576,-2719,-2071,-1215,-1520,-1539,-1809,-2658,-3036,-2847,-2326,-2064,-1933,-1971,-2457,-3379,
-4120,-3927,-4316,-3715,-3564,-3541,-2762,-2716,-3549,-4741,-5647,-6129,-5219,-4413,-3479,-2901,
-2511,-1535,-2214,-3290,-4536,-5011,-3908,-2361,-2106,-1767,-1470,-1493,-1898,-2719,-3560,-3437,
-2662,-856,382,980,1111,1285,602,220,-636,-1277,-285,984,2669,3121,3117,3128,
2878,2581,2476,2368,3043,4089,4606,5042,5416,4363,4189,4382,4378,5385,5242,5613,
6226,6889,6519,5130,4100,3229,3024,3310,4351,5339,5910,6858,6642,5462,3992,3283,
3371,3522,4108,4320,4513,4667,5377,4556,3803,3387,2820,3217,3202,2827,3009,2619,
2789,2284,899,582,1277,1666,2993,3537,3614,3271,3040,2638,2071,1061,532,1624,
2187,2916,2839,2739,2654,1655,1196,945,1589,1898,2770,3510,3522,3240,2800,2426,
2195,2573,2488,2415,3360,3514,3946,2592,906,-143,8,752,1250,2145,2870,4120,
4178,3275,2260,1196,1092,1616,2527,2569,3167,3661,3425,2750,1377,166,370,1493,
2523,2978,2789,2912,2596,1605,324,116,305,1150,2546,3553,3734,3641,2851,1728,
1450,702,174,459,922,1489,760,501,-320,-876,-1169,-478,258,883,1782,2399,
2511,1528,683,-779,-1389,-945,-409,424,552,1304,1014,-174,-976,-1774,-2542,-1813,
-1624,-640,77,644,625,-706,-1836,-1828,-2160,-1813,-1570,-764,-833,-1281,-1319,-1300,
-1929,-2966,-3294,-3657,-3360,-2935,-2530,-3256,-3692,-3946,-4926,-5782,-5740,-4652,-4058,-3171,
-3040,-3240,-3715,-4158,-4158,-4590,-4077,-3958,-3364,-3240,-3314,-2935,-3032,-3040,-3557,-4135,
-3761,-3503,-3221,-2561,-2237,-2021,-3070,-3680,-4232,-4525,-4621,-4617,-4467,-4625,-3468,-3923,
-3996,-4729,-5616,-5597,-5466,-4575,-4347,-4556,-4085,-4255,-4478,-5177,-5435,-5686,-4590,-4652,
-4455,-4097,-4625,-4853,-5844,-6453,-6488,-6276,-5462,-4567,-3564,-3036,-2746,-2808,-3368,-3923,
-3996,-3896,-3360,-2681,-2241,-2002,-1327,-1065,-1350,-2075,-2172,-2218,-1574,-891,-710,-420,
-625,-1447,-1431,-1219,-567,-177,166,744,1204,1740,1582,964,586,417,1034,1385,
1250,1489,2484,2943,3263,2939,3178,3101,3757,4043,4189,4679,4648,5126,5636,4694,
4343,4421,4232,5505,5917,6523,7128,6693,6519,5547,5022,5103,5366,6110,6677,6878,
6866,6083,5366,4309,3634,3024,3205,3823,4806,5354,5960,6133,6137,6156,5709,5227,
5508,5543,5848,5775,6064,6253,5848,4980,4883,4826,5331,5925,6423,6596,6199,5844,
4934,4162,3614,3375,3094,3333,3792,3576,3800,3155,2916,2419,1732,1620,1281,1068,
1373,1431,1300,486,177,-309,-255,328,451,845,1165,1177,845,598,-687,-872,
-1026,-999,-193,93,278,602,-27,-270,-301,-405,177,131,733,957,617,721,
46,-1261,-1142,-1539,-798,-879,-478,-27,-378,-652,-1084,-1134,-1558,-795,-444,-309,
-181,305,363,216,-212,-540,-860,170,413,984,1944,2453,3414,2858,2943,2233,
1879,2137,2052,1813,1605,1458,1153,1003,891,791,806,976,1531,1813,1593,1701,
1215,775,559,-62,328,710,933,1211,1254,1431,1786,1258,544,243,-46,-528,
-648,-725,-729,-872,-899,-1489,-1836,-1979,-2133,-2071,-1767,-1605,-1501,-744,-1578,-1396,
-1790,-2492,-2330,-1620,-1007,-1801,-1450,-960,-1512,-1184,-1412,-1543,-1350,-1485,-1501,-1863,
-1551,-2299,-2129,-2149,-2492,-2156,-2129,-2044,-1859,-1169,-918,-1011,-1605,-1805,-2125,-1759,
-1632,-1412,-1288,-860,-702,-1204,-1632,-2299,-1670,-602,-316,-359,208,-69,-185,-451,
-891,-1261,-710,-505,-613,-1026,-1558,-1828,-1709,-1643,-1782,-2014,-1450,-1593,-1223,-741,
-1192,-945,-906,-1404,-1898,-1817,-2021,-2581,-2257,-2257,-1913,-1898,-2507,-2523,-2276,-2773,
-2928,-2357,-2561,-2295,-2276,-2357,-2488,-3090,-3182,-3155,-3202,-2770,-2542,-2345,-1963,-2118,
-2214,-2542,-2584,-2696,-3236,-3364,-3398,-3171,-3314,-3449,-3344,-3070,-2781,-2160,-2253,-1840,
-1674,-1844,-1312,-852,-1196,-1636,-1643,-1377,-976,-899,-420,-1335,-1705,-1906,-2357,-2800,
-3259,-3321,-3097,-2781,-3194,-3344,-3753,-3923,-3927,-4266,-4135,-4509,-4147,-3398,-3155,-2689,
-3082,-3140,-2986,-3059,-2530,-2565,-2561,-2546,-2847,-2858,-2843,-3464,-3375,-3537,-3410,-3117,
-3167,-3317,-2955,-2812,-2955,-3040,-2708,-2797,-2287,-2376,-2446,-1940,-1690,-1335,-744,-297,
-347,-181,-791,-1038,-1165,-1539,-1231,-1663,-1867,-1458,-1497,-837,-123,-644,-1068,-1501,
-945,-586,-193,-694,-899,-316,-706,-806,-621,-613,-85,-147,343,336,393,590,
791,1420,1562,1755,1663,1906,2422,2272,2827,2619,2473,3036,2708,2970,2727,2596,
2434,2017,2206,2010,2191,2465,2430,2997,2928,2353,2584,2731,2716,2272,2241,2102,
2368,2311,2056,1620,1150,1840,2515,3144,3159,3379,2484,1867,1304,876,1126,1574,
1771,1963,1381,1130,1393,910,1443,1061,1686,2068,2689,2947,3051,2619,2422,2114,
2295,2388,2870,3248,3410,3900,3672,2955,2137,2102,2503,3425,4189,4640,4941,4988,
5069,4675,4008,3314,3479,3884,4721,5038,4949,4988,5443,5532,5219,4756,4478,4988,
5767,5975,5589,5354,4783,5026,4629,4421,4841,5261,5601,5844,5030,4309,3225,3082,
2924,2334,2662,1859,2014,2426,2156,2276,1794,1439,1227,559,-66,-104,258,1373,
1481,1427,1238,1153,1261,1531,1674,1277,663,-370,-968,-1909,-2453,-3136,-2592,-1933,
-347,748,89,-964,-3892,-6365,-7750,-8278,-7707,-5242,-2600,-471,-471,-1404,-2808,-4891,
-5717,-5717,-4440,-3395,-2523,-1362,-1030,-980,-1196,-1940,-1909,-2253,-1998,-1944,-1300,-247,
-552,-1177,-3148,-4637,-4818,-4644,-3375,-1709,-463,501,154,-1431,-3460,-5072,-5620,-5142,
-4174,-2604,-1134,-860,-625,-1844,-3198,-4185,-4278,-3580,-2611,-2287,-1871,-2060,-2916,-3726,
-5180,-5285,-4212,-2307,239,1188,1493,787,-189,-1011,-1809,-2276,-1913,-706,1651,2689,
3236,2901,1528,432,-501,-2237,-2168,-1566,324,2056,2422,2611,1358,-15,-482,-1281,
-1095,-54,1022,3051,3510,3171,1890,220,193,247,771,2318,4016,5485,6060,5076,
3352,1466,795,1207,2527,4259,5967,6959,6696,6338,4552,3225,2214,3514,4775,5242,
5651,5732,4922,4459,3726,3020,3070,3584,5115,5998,6237,6056,4964,3433,2789,2168,
1686,2422,3317,4124,5030,5354,4671,3931,3746,2800,3167,4054,4814,5173,4529,3614,
2989,1778,953,1030,2052,3140,4181,4540,3888,2029,459,-741,-1759,-2164,-1304,-922,
-509,-247,-23,-960,-1886,-2284,-2461,-1836,-1041,-582,-783,-1597,-2689,-3016,-3445,-2858,
-2071,-914,505,544,127,-802,-1998,-2773,-2889,-3005,-1852,-725,633,1589,1080,-933,
-2777,-3753,-4120,-3522,-3229,-2091,-1161,-675,-1327,-2665,-4178,-3958,-3078,-2692,-1238,-1315,
-714,-424,-1589,-2303,-3969,-3938,-3070,-1211,428,945,918,1088,224,-752,-2349,-3649,
-3213,-2257,-1196,-1701,-1389,-617,640,247,-374,-825,-968,-1180,-806,-710,-1427,-1547,
-2033,-2168,-2527,-3167,-2681,-1331,-428,-170,-571,-1462,-2145,-2083,-2260,-2449,-1828,-883,
73,428,181,-116,-127,-177,143,428,401,54,710,964,1041,1817,1238,1501,
2079,2380,2480,2422,2627,3155,2808,2689,2438,2692,3445,3873,4046,2924,3418,2689,
2569,3286,2642,2843,2538,1879,1782,2122,2314,1728,1582,1987,1277,320,359,258,
89,-309,-498,-721,-741,-255,-27,54,-802,-1628,-2017,-2017,-2083,-2446,-2272,-1474,
-1362,-1315,-1481,-1894,-2322,-2295,-2326,-3456,-3761,-2689,-930,-77,-710,-1917,-3352,-3965,
-3819,-2924,-2650,-1994,-1169,-1528,-2334,-3140,-4579,-5605,-5103,-4721,-4289,-4255,-3580,-3144,
-3283,-4073,-4698,-5173,-5481,-5026,-4725,-4868,-4505,-3695,-3622,-4016,-5026,-5578,-5350,-4972,
-3711,-2943,-2835,-2129,-2079,-2959,-3734,-4181,-3962,-2750,-1728,-1983,-2750,-3827,-4012,-5192,
-6145,-6882,-6600,-5408,-3861,-3780,-5315,-6102,-7036,-7260,-7128,-7044,-6396,-6230,-5165,-3877,
-4178,-4347,-4864,-6214,-6149,-5894,-5863,-5346,-4741,-3950,-3819,-4351,-5057,-6122,-6858,-5929,
-4421,-3950,-4043,-3950,-3402,-3749,-4640,-5767,-7051,-6500,-5331,-4282,-3240,-2500,-2272,-2021,
-2820,-4756,-5651,-4745,-2654,-2102,-2692,-3209,-3013,-3719,-4270,-4926,-5748,-4185,-2199,-1273,
-2214,-2503,-2480,-2758,-2847,-3688,-3680,-1431,710,1890,1859,378,-644,-1153,-1285,-914,
-744,-216,1092,2149,2152,2172,933,694,1520,2152,2762,2978,3830,4787,5177,4679,
2669,1068,1254,2129,3476,4752,4853,4833,3865,3425,2438,2183,2399,2974,4232,4571,
4779,4953,4598,3742,2511,1126,586,748,2696,4637,5076,5022,4274,3213,2060,1825,
2515,2916,4023,4806,4926,4968,4683,3857,3568,3429,3410,3182,3368,4316,3472,2928,
2758,1288,540,625,1319,1944,3047,4390,4772,4571,3800,2253,1736,2473,3653,4625,
5161,5435,5188,5169,4478,2912,1767,1871,2827,3472,4482,5400,5898,5570,5146,4212,
4085,4289,4760,6284,6824,6357,5871,5092,4351,4401,3857,3726,4598,5678,7098,7564,
6554,4637,3094,2203,1840,2260,2962,4127,5061,5304,4995,3634,2889,2685,2581,3433,
4212,4891,5701,5207,4189,2257,559,274,980,1543,2372,3086,4066,4077,2689,1971,
-247,-1956,-2372,-2179,-1979,-1898,-1103,-984,-1350,-1925,-1771,-710,413,741,1277,941,
-266,-1068,-3105,-4413,-5578,-5991,-5308,-4278,-1728,258,1265,1385,69,-1115,-3040,-4988,
-5215,-5169,-4297,-3128,-2862,-2507,-2187,-1821,-2214,-1281,366,1747,2403,1767,309,-1474,
-2611,-3267,-2646,-2176,-883,779,1836,2365,1304,312,-1520,-2816,-2658,-2002,-1273,-339,
802,486,135,-949,-1462,-1886,-1813,-1041,-274,1238,2071,2033,1566,463,-721,-949,
-66,1180,2160,3356,3962,3545,2962,2299,2469,2955,3140,4081,4660,4741,3996,2912,
1666,679,297,1593,3414,4683,5994,6315,4849,2935,1435,798,501,972,1663,2206,
3584,3410,2993,1813,771,1107,1732,2384,2935,3591,4328,3603,2118,1211,444,463,
1281,1520,957,710,324,-690,-1940,-2982,-3190,-3124,-2523,-2133,-1493,-1744,-2642,-3113,
-4313,-5377,-6014,-5497,-3962,-2380,-1350,-1211,-2372,-3703,-4413,-4463,-3649,-3302,-2152,-1319,
-876,-1200,-1582,-2241,-1967,-2365,-1817,-1092,-1192,-1524,-1558,-1651,-2353,-2577,-3128,-2449,
-1840,-1593,-914,-679,-208,-19,-748,-1296,-1763,-1852,-1886,-1979,-1404,-1126,-374,123,
73,-4,-258,-552,-906,-698,-289,216,355,35,-451,-359,-197,-158,4,417,
1358,1427,1994,2237,2372,1832,1886,953,571,1223,899,1238,1720,941,741,555,
243,224,517,1142,2010,2939,3553,2993,2654,2368,2122,2407,3040,3560,4162,4679,
4602,3248,2233,1466,1277,2125,2854,3626,4806,4953,4428,3680,2361,1265,1246,1566,
2484,3263,3422,2827,1817,1038,687,447,54,208,355,629,609,382,-312,-413,
-779,-841,-436,436,760,775,436,27,-127,-501,-1126,-1092,-498,19,694,860,
316,-339,-1030,-1659,-2415,-2322,-2446,-1879,-1435,-1774,-2218,-3043,-3263,-3422,-2901,-2546,
-2604,-1898,-1095,-1593,-2349,-3441,-3753,-4012,-3861,-2646,-2461,-1705,-1161,-679,-1358,-1859,
-2476,-2962,-3148,-2623,-1566,-714,-201,-77,301,-420,-1431,-1327,-343,351,1242,1439,
1296,1169,714,177,-1041,-914,-625,212,903,806,1180,1393,1053,127,-274,-501,
-58,671,949,933,239,-567,-964,-428,-328,636,1084,2133,2773,2303,1628,58,
-1099,-1825,-1292,-613,690,1867,2191,2719,2627,1983,675,-393,-837,-509,-162,104,
636,1524,2268,2291,825,-197,96,324,1057,1007,621,228,-4,-432,-467,-513,
-243,-262,-108,-663,-1400,-1852,-2824,-3121,-3695,-3587,-3522,-2797,-2415,-2511,-2700,-4043,
-3726,-3989,-4120,-5223,-5578,-5636,-5099,-4235,-4718,-4937,-5516,-5508,-5192,-5724,-5775,-6257,
-5821,-5802,-5717,-5207,-5559,-6129,-5917,-5728,-5593,-5875,-6295,-5562,-5508,-5670,-5856,-6195,
-5011,-4305,-3595,-3927,-4482,-4903,-4961,-5748,-6338,-6627,-6257,-5130,-5022,-4235,-3680,-3259,
-2947,-3032,-3074,-2966,-2723,-1933,-1416,-525,-39,-702,-1300,-1504,-1736,-2338,-1574,-1612,
-1300,-1346,-1041,-625,-779,-552,-444,-54,8,833,1416,2149,2627,2334,2191,1258,
609,428,1111,1740,2515,3418,4077,3811,3279,2484,1250,2330,2361,2534,3109,3232,
3236,3302,3082,2376,1990,1747,1774,1840,2665,2453,2129,1940,1003,-177,-451,432,
1231,1906,2044,1867,1227,903,201,-93,355,-374,-77,201,359,-62,162,-440,
-1277,-1103,-825,-652,-922,-127,409,656,494,228,-849,-1065,-320,-42,370,-19,
228,312,-737,-1092,-995,-829,-795,-768,-1215,-1103,-710,27,39,-845,-1207,-744,
-505,-733,-251,-12,-12,39,-343,-417,-77,660,1971,2754,2800,2758,2766,2897,
2052,1728,1300,633,440,424,999,459,586,579,239,177,62,725,1389,1771,
2102,1740,2006,1794,972,687,629,1389,2071,2642,3128,3371,3954,3310,2619,2237,
1825,2635,2554,2978,3059,2187,2276,1705,1740,895,1173,1886,2442,2889,2924,2635,
1774,1470,945,548,486,444,1450,1651,2546,3595,2901,2145,2075,1431,1123,1531,
1963,2199,2060,1732,1790,1022,459,930,1111,1296,1852,2272,2962,2168,1944,1373,
725,675,833,1728,1030,1477,1049,991,968,96,100,-444,490,1153,1045,1477,
814,837,-224,-1666,-1960,-2253,-1906,-710,66,413,-131,-579,-957,-1628,-1863,-2303,
-2530,-2453,-1975,-2392,-2449,-2515,-2415,-2249,-2407,-2152,-2623,-2766,-3055,-3175,-3950,-4698,
-5308,-5678,-5126,-4957,-4903,-4355,-4417,-3595,-3368,-4116,-5458,-6519,-5763,-5609,-4991,-4370,
-3692,-3094,-3074,-4340,-4822,-5204,-4880,-4266,-3275,-3337,-3645,-4104,-5165,-5755,-6411,-5933,
-4729,-4235,-2658,-2295,-1512,-1616,-2438,-1994,-2326,-2384,-1520,-621,-19,69,-903,-987,
-1258,-1412,-324,147,363,683,1323,1504,1489,721,31,-123,-4,459,231,675,
1315,1223,1782,2122,1701,1693,2125,3900,4910,5277,5566,5817,5512,4610,3796,3626,
3830,4232,5755,6473,6280,6322,6187,4937,4228,3869,4104,5369,5069,5555,4714,3472,
2982,2820,2723,2635,3715,4451,4984,4853,4756,4104,2723,1894,1095,463,671,1558,
2407,2295,2172,2079,1080,-332,-714,-575,-814,23,802,1362,1616,1103,879,810,
23,486,1771,1601,2052,2299,2206,220,-1246,-1990,-2496,-2160,-957,1134,1825,1821,
1516,980,-729,-1813,-2341,-2318,-1246,-1003,582,1173,336,-158,-1821,-2592,-3047,-2700,
-2253,-2276,-2322,-2912,-3788,-3591,-3854,-3989,-3495,-2727,-1458,-1366,-586,-575,-1169,-2384,
-4467,-4151,-3703,-3121,-2627,-1180,-1389,-2160,-1200,-1682,-2619,-3101,-2203,-1497,-1778,-1285,
-1612,-2473,-2905,-2800,-2199,-1308,-1119,139,845,440,316,737,1150,559,953,2476,
2446,1852,1636,976,1173,397,262,1107,1007,2010,3302,3526,2561,1092,652,93,
-228,-359,-667,-23,756,1466,1331,1011,1092,1458,1655,1300,320,390,1076,1007,
1007,-656,-829,-671,-567,-42,787,1443,2037,2758,2237,293,-2264,-3151,-2804,-2654,
-2311,-1801,-420,1362,1759,1898,1443,-212,-957,-1558,-1339,-1547,-968,1053,1520,1489,
814,455,-108,154,-204,89,293,-235,104,177,-914,-2079,-2893,-2014,-1285,-255,
710,1327,544,-351,-714,-1929,-2314,-3229,-2912,-1836,-957,-582,-613,-856,-1871,-2916,
-3040,-3279,-3923,-3144,-2642,-2141,-2812,-3757,-4405,-4332,-4513,-5393,-4775,-3800,-3317,-3283,
-3811,-4610,-6006,-6338,-5979,-6619,-6685,-5651,-4170,-3236,-3325,-3533,-4278,-5265,-5227,-4660,
-4721,-4124,-3495,-2611,-2854,-3622,-4016,-4513,-3599,-2550,-1412,-930,-482,220,575,-54,
-764,-899,-46,544,1072,1651,1393,1929,2446,2064,2411,2527,2766,3348,3738,4656,
4008,4131,4907,4760,4667,4613,3985,4988,5593,5493,6002,5859,6160,5485,5254,5404,
5300,5273,6237,7310,7638,7387,6507,5948,5026,5184,5477,5713,6203,7028,7858,7059,
6002,5450,5373,5211,4899,5223,5443,6068,5694,5153,5072,3449,3495,3491,4162,4478,
4922,5667,5948,5481,4806,3884,4058,4521,4783,5913,6295,5678,5153,4494,3668,2534,
2052,2631,3113,4004,4289,3977,3020,2064,1412,768,31,-359,150,860,1292,1099,
320,262,-81,-660,-405,521,980,1512,1663,1319,85,-910,-1489,-636,-135,1115,
2623,3263,3433,2469,1632,567,-158,-147,960,1798,2268,2442,2797,1740,328,-328,
-771,-1269,-636,555,1138,1315,552,-405,-1443,-1844,-2542,-1971,-825,343,-255,-359,
-814,-2334,-2557,-2762,-2820,-1713,-1161,-374,116,-181,-876,-1767,-2611,-3209,-2542,-1589,
-609,181,525,521,166,-949,-1416,-1744,-1528,-1300,-1026,-131,-216,-891,-2156,-3371,
-3765,-3830,-3209,-2530,-1933,-1732,-1582,-1979,-2565,-3977,-4070,-3290,-1909,-1153,-212,162,
204,-39,-1053,-1188,-1493,-744,806,1836,2287,2970,3302,2908,1690,1107,525,424,
1038,1682,2361,2187,1663,1427,872,-42,-405,282,1408,1960,1312,1420,829,-447,
-471,-262,-143,760,1447,2280,3151,3094,2974,2322,1717,1346,1447,1952,2326,3121,
3391,2731,2299,1720,1296,1038,1443,1620,2851,2897,2002,1489,517,-208,-567,-170,
413,1277,1663,1894,1072,914,733,-12,-235,559,1111,1960,2218,2249,2210,1180,
1331,706,980,980,1211,1277,1913,1940,1582,1285,910,714,201,305,1018,1369,
2276,2095,1547,1234,729,513,170,444,1308,1258,2133,2206,1956,1196,104,609,
555,1161,2110,2746,3074,2804,2176,872,-58,-355,-42,505,1138,1651,2106,1855,
1323,447,-374,-895,-312,856,1331,1477,1570,980,228,-235,-563,-663,-359,382,
872,679,-282,-864,-1701,-2064,-2793,-2878,-2608,-1771,-1288,-1701,-2284,-2847,-3333,-3765,
-3618,-3992,-3977,-2908,-2627,-2515,-3094,-3923,-4347,-4305,-4367,-4116,-3653,-3861,-3472,-3877,
-4922,-5551,-6141,-5778,-5300,-5273,-4775,-4359,-4224,-4289,-5184,-6207,-6820,-7325,-6747,-6334,
-6106,-5682,-5555,-5682,-5890,-6187,-6531,-7009,-6199,-5886,-5200,-5366,-5389,-4926,-5061,-5605,
-5200,-5069,-5381,-4853,-4845,-5119,-5593,-6064,-6785,-6565,-6272,-5315,-5231,-4872,-4189,-4401,
-5312,-5620,-5670,-5921,-5423,-5119,-5458,-5470,-5099,-4475,-4586,-5435,-5813,-5755,-5655,-5690,
-5362,-5528,-5786,-5655,-5273,-4988,-5061,-4934,-4324,-3769,-2746,-3001,-2739,-2191,-2457,-2577,
-2785,-2750,-2592,-1736,-1219,-663,-509,-621,-787,-405,-1269,-1520,-829,-640,35,432,
413,285,-143,382,710,451,62,96,582,1126,1007,663,918,1150,1381,2025,
1952,2368,3043,3279,4043,3981,3796,4247,4556,4706,4918,4849,4656,4482,5053,4451,
3992,3719,3576,4093,3827,3244,3881,4185,3703,3688,3175,2689,2947,3580,3935,3819,
3286,2743,2511,2924,3063,3468,3321,2615,3240,3371,2916,2916,2419,1825,2179,2241,
2415,3009,3537,3591,2970,2920,2758,2677,2608,2804,2758,2041,1863,2388,1751,1169,
864,733,444,282,374,-312,-305,-444,93,285,-139,-409,-586,-771,-1300,-1585,
-1929,-1724,-1489,-1979,-1921,-1736,-1277,-922,-798,-77,-444,-760,-494,-586,-552,-428,
-779,-768,-1269,-1597,-1396,-1474,-895,-783,-1188,-1053,-1111,-1068,93,35,39,-548,
-744,-316,104,413,602,-46,-270,-174,-567,-328,62,289,528,706,737,644,
181,285,189,12,316,324,77,640,876,937,1254,1462,1616,1801,1717,1786,
1435,1917,1369,725,517,-108,231,332,582,463,370,312,432,359,170,-255,
-1057,-2037,-2438,-2353,-2168,-1987,-1489,-1701,-1840,-1736,-2125,-2087,-1501,-1828,-2345,-2357,
-2762,-3094,-2935,-2469,-2214,-1674,-1470,-1242,-945,-1254,-945,-1177,-1940,-1593,-1535,-1385,
-494,201,19,-185,-575,-845,-266,-181,312,-62,-216,-444,-351,-775,-544,-96,
-540,-351,-760,-687,-733,-509,-347,-112,-1238,-1990,-2249,-2530,-2260,-2137,-1767,-933,
-779,-116,66,-158,-100,-258,-945,-1817,-1609,-1285,-1072,-804,-1421,-1429,-1556,-1510,
-704,-121,-341,-299,-1033,-1625,-1955,-2010,-1766,-1457,-650,-108,329,11,306,-92,
-249,-431,-1036,-1299,-947,-706,-455,-40,-237,-104,25,-485,-313,-391,-404,-406,
-853,-1002,-968,-1105,-1075,-766,-899,-980,-231,486,1010,1412,1245,856,776,645,
782,500,340,1038,941,1102,1259,1073,1090,902,765,1098,1272,886,1203,1792,
999,1200,1361,1145,1370,1741,2046,2266,2050,1497,1193,1602,1368,1117,1486,1740,
1828,1860,2274,2068,2215,2368,2288,2522,2093,2214,2292,1903,1658,1749,1353,1117,
1150,1126,1075,1759,2181,2400,2521,2153,2147,1889,1757,1852,2083,1915,2011,2404,
1979,2080,2126,1767,1709,1962,1870,2165,2158,1954,1833,1941,1859,1723,2058,2113,
2393,2305,2455,2104,1750,1607,1349,1208,1212,1057,1313,1417,1229,1652,1142,1094,
702,370,386,478,755,787,433,265,119,-278,-358,-523,-741,-828,-1002,-1140,
-1182,-1053,-1104,-1295,-1572,-1594,-1490,-1318,-1467,-1668,-2062,-2569,-2800,-2808,-2676,-2230,
-1558,-1221,-1080,-718,-875,-1062,-833,-990,-1221,-1009,-1052,-1048,-692,-629,-535,-68,
68,163,267,285,568,407,118,187,-287,-599,-492,-520,-200,62,454,1097,
1399,1397,1157,1028,886,911,818,1008,979,919,1036,841,749,534,502,801,
790,1156,1313,1319,1194,629,562,244,257,386,496,707,769,870,490,186,
-95,-232,-61,-62,252,432,409,592,354,235,176,43,172,349,828,876,
776,658,523,334,154,21,83,196,408,516,324,255,-106,-234,-451,-612,
-683,-466,-445,-396,-362,-555,-610,-476,-408,-377,-285,-368,58,52,-64,-284,
-608,-667,-640,-404,-362,-263,-198,-194,-58,-279,-408,-488,-545,-410,-406,-500,
-581,-489,-562,-593,-505,-485,-423,-292,-141,-157,-287,-401,-412,-405,-305,-219,
-241,-165,-124,-83,-67,-9,-246,-171,-104,-4,23,60,232,327,326,206,
234,163,265,352,366,240,209,206,150,243,287,365,407,421,451,471,
455,496,371,306,272,180,222,253,300,260,211,111,110,81,51,122,
72,66,133,65,75,5,34,81,93,160,135,125,178,154,86,3,
-29,-55,-8,45,47,1,-14,3,0,-27,8,-23,-14,-33,-21,-41,
-92,-86,-72,-63,-31,-39,-33,-7,10,-9,-15,-37,-10,6,-12,-16,
-26,-27,-10,-22,-13,-2,-11,-11,-16,-14,-17,-12,-14,-14,-10,-12,
-11,-5,0
};

static void gen_sounds(void) {
    static const float LEN[SN_COUNT] = {0.18f, 0.17f, 0.18f, 0.20f, 0.32f, 0.14f, 0.11f, 0.24f, 0.12f, 0.10f, 0.16f, 0.28f,
        1.30f, 0.90f, 0.07f, 0.60f, 0.30f, 0.70f, 0.20f, 0.40f, 0.25f, 0.035f, 0.18f, 0.28f, 1.20f,
        0.34f, 0.30f, 2.90f, 1.45f, TANK_N / (float)SRATE, 2.40f, 1.00f, 0.90f};
    int off = 0;
    for (int id = 0; id < SN_COUNT; id++) {
        int n = (int)(LEN[id] * SRATE);
        if (off + n > SNDMEM) n = SNDMEM - off;
        float lp = 0, lp2 = 0, ph = 0, gate = 1;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SRATE, p = (float)i / n, w = snoise(), s = 0;
            switch (id) {
            case SN_STONE: lp += (w - lp) * 0.40f; s = lp * expf(-t * 24) * 1.3f + sinf(2 * PI * 95 * t) * expf(-t * 35) * 0.4f; break;
            case SN_WOOD:  lp += (w - lp) * 0.25f; ph += (190 - 80 * p) / SRATE; s = (sinf(2 * PI * ph) * 0.7f + lp * 0.7f) * expf(-t * 26); break;
            case SN_GRASS: lp += (w - lp) * 0.16f; s = lp * sinf(PI * p) * (0.6f + 0.4f * sinf(t * 190)) * 1.6f; break;
            case SN_SAND:  if ((i % 90) == 0) gate = 0.25f + fabsf(snoise()); lp += (w - lp) * 0.55f; s = (w - lp) * gate * (1 - p) * 0.7f; break;
            case SN_GLASS: s = (sinf(2 * PI * 2100 * t) + sinf(2 * PI * 3170 * t) * 0.7f + sinf(2 * PI * 4300 * t) * 0.5f) * expf(-t * 15) * 0.3f + w * expf(-t * 60) * 0.6f; break;
            case SN_CLOTH: lp += (w - lp) * 0.07f; s = lp * sinf(PI * p) * 2.2f; break;
            case SN_PLACE: lp += (w - lp) * 0.2f; s = sinf(2 * PI * 135 * t) * expf(-t * 38) * 0.8f + lp * expf(-t * 45); break;
            case SN_HURT:  ph += (340 - 190 * p) / SRATE; lp += ((ph - floorf(ph) < 0.5f ? 0.7f : -0.7f) - lp) * 0.3f; s = lp * (1 - p); break;
            case SN_HIT:   lp += (w - lp) * 0.3f; s = (lp + sinf(2 * PI * 110 * t) * 0.6f) * expf(-t * 30); break;
            case SN_PICK:  ph += (650 + 900 * p) / SRATE; s = sinf(2 * PI * ph) * sinf(PI * p) * 0.5f; break;
            case SN_EAT:   lp += (w - lp) * 0.35f; s = lp * (burst(t, 0, 45) + burst(t, 0.07f, 55) * 0.8f) * 1.2f; break;
            case SN_BURP:  ph += (115 + 25 * sinf(t * 55) - 40 * p) / SRATE; lp += (saw(ph) - lp) * 0.18f; s = lp * sinf(PI * p) * 1.2f; break;
            case SN_BOOM:  lp += (w - lp) * (0.20f - 0.17f * p); lp2 += (lp - lp2) * 0.4f; s = lp2 * expf(-t * 3.0f) * 2.6f + sinf(2 * PI * (62 - 30 * p) * t) * expf(-t * 4) * 0.7f; break;
            case SN_FUSE:  lp += (w - lp) * 0.5f; s = (w - lp) * (0.15f + 0.5f * p) * (p > 0.95f ? (1 - p) * 20 : 1); break;
            case SN_BEEP:  s = sinf(2 * PI * 1250 * t) * (1 - p) * 0.45f; break;
            case SN_BAA: { float vib = 0.65f + 0.35f * sinf(2 * PI * 17 * t); ph += (330 + 12 * sinf(2 * PI * 7 * t) - 45 * p) / SRATE;
                lp += (saw(ph) - lp) * 0.35f; lp2 += (lp - lp2) * 0.06f; s = (lp - lp2) * vib * sinf(PI * p) * 1.1f; break; }
            case SN_OINK:  ph += (165 + 60 * sinf(t * 40)) / SRATE; lp += (saw(ph) * 0.8f + w * 0.35f - lp) * 0.22f;
                s = lp * (p < 0.45f ? sinf(PI * p / 0.45f) : (p > 0.55f ? sinf(PI * (p - 0.55f) / 0.45f) : 0)) * 1.4f; break;
            case SN_GROAN: ph += (96 - 28 * p + 5 * sinf(t * 21)) / SRATE; lp += (saw(ph) + w * 0.15f - lp) * 0.09f; s = lp * sinf(PI * p) * 1.4f; break;
            case SN_SHEAR: lp += (w - lp) * 0.6f; { float e = burst(t, 0, 80) + burst(t, 0.09f, 70); s = ((w - lp) * 0.8f + sinf(2 * PI * 3400 * t) * 0.25f) * e; } break;
            case SN_SPLASH: lp += (w - lp) * (0.45f - 0.35f * p); s = lp * expf(-t * 8) * 1.2f; break;
            case SN_IGNITE: lp += (w - lp) * 0.5f; s = (w - lp) * (burst(t, 0, 90) + 0.35f * burst(t, 0.05f, 12)); break;
            case SN_CLICK: s = sinf(2 * PI * 900 * t) * (1 - p) * 0.35f; break;
            case SN_CRAFT: s = sinf(2 * PI * (p < 0.5f ? 520 : 780) * t) * sinf(PI * fmodf(p * 2, 1.0f)) * 0.45f; break;
            case SN_BREAKTOOL: s = w * expf(-t * 22) * 0.8f + sinf(2 * PI * (420 - 300 * p) * t) * (1 - p) * 0.4f; break;
            case SN_SLEEP: { int k = (int)(p * 3); if (k > 2) k = 2; static const float F[3] = {392, 330, 262};
                float q = p * 3 - k; s = sinf(2 * PI * F[k] * t) * sinf(PI * (q > 1 ? 1 : q)) * 0.35f; } break;
            case SN_DOOR:  ph += (170 + 130 * sinf(t * 31) * (1 - p) + 90 * p) / SRATE; lp += (saw(ph) - lp) * 0.16f;
                s = lp * sinf(PI * p) * 0.7f + burst(t, 0.24f, 45) * (w * 0.4f + sinf(2 * PI * 120 * t) * 0.5f); break;
            case SN_CHEST: ph += (260 + 90 * sinf(t * 55) + 140 * p) / SRATE; lp += (saw(ph) - lp) * 0.22f;
                s = lp * sinf(PI * p) * 0.6f + burst(t, 0, 60) * w * 0.35f; break;
            case SN_RUMBLE: lp += (w - lp) * 0.045f; lp2 += (lp - lp2) * 0.12f;
                s = (lp2 * 5.0f + sinf(2 * PI * 43 * t + sinf(t * 9) * 3) * 0.33f + lp * sinf(t * 23) * sinf(t * 7) * 1.3f)
                    * clampf(p * 6, 0, 1) * clampf((1 - p) * 4, 0, 1) + burst(t, 0, 7) * lp * 2.0f; break;
            case SN_PORTAL: ph += (70 + 260 * p * p) / SRATE;
                s = (sinf(2 * PI * ph) + sinf(2 * PI * ph * 1.503f) * 0.6f) * (0.55f + 0.45f * sinf(t * 38 * (1 + p))) * sinf(PI * p) * 0.5f; break;
            case SN_TANK: s = tank_ref[i < TANK_N ? i : TANK_N - 1] / 22000.0f; break; /* kullanici kaydi */
            case SN_ROAR: { /* boss kukremesi: derin, catlak, titresimli */
                float env = clampf(p * 10.0f, 0, 1) * powf(1.0f - p, 0.7f);
                ph += (62 + 38 * sinf(PI * p) - 14 * p + 7 * sinf(t * 31)) / SRATE;
                lp += (saw(ph) * 0.9f + w * 0.55f - lp) * 0.14f; lp2 += (lp - lp2) * 0.5f;
                s = (lp * 1.5f + lp2 * 0.6f) * env * (0.75f + 0.25f * sinf(t * 52)); } break;
            case SN_CHARGE: ph += (180 + 1500 * p * p) / SRATE; /* yukselen sarj sesi */
                s = (saw(ph) * 0.35f + sinf(2 * PI * ph) * 0.45f) * (0.25f + 0.75f * p) * (0.8f + 0.2f * sinf(t * 70)); break;
            case SN_LASER: ph += (820 + 140 * sinf(t * 47)) / SRATE; /* vizildayan isin */
                s = ((ph - floorf(ph) < 0.5f ? 0.3f : -0.3f) + w * 0.22f + sinf(2 * PI * ph * 0.5f) * 0.35f)
                    * clampf(p * 25, 0, 1) * clampf((1 - p) * 8, 0, 1); break;
            }
            s = clampf(s, -1.0f, 1.0f);
            if (i >= n - 32) s *= (n - i) / 32.0f; /* sonda tik sesi olmasin */
            sndmem[off + i] = (short)(s * 22000.0f);
        }
        snds[id].off = off; snds[id].len = n;
        off += n;
    }
}
static void init_audio(void) {
    for (int i = 0; i < 1024; i++) sintab[i] = sinf(2.0f * 3.14159265f * i / 1024.0f);
    gen_sounds();
    audio_start();
}
/* vol 0..1, pan -1 (sol) .. 1 (sag) */
static void snd_pan(int id, float vol, float pitch, float pan) {
    vol *= sndVol / 5.0f;
    if (vol < 0.02f) return;
    for (int k = 0; k < NVOICE; k++) {
        Voice *v = &voices[k];
        if (v->on) continue;
        v->d = sndmem + snds[id].off;
        v->pos = 0;
        v->end = (u32)snds[id].len << 16;
        v->step = (u32)(pitch * (SRATE / 44100.0f) * 65536.0f);
        v->vl = (int)(256 * vol * clampf(1.0f - pan, 0, 1));
        v->vr = (int)(256 * vol * clampf(1.0f + pan, 0, 1));
        __asm__ volatile("" ::: "memory");
        v->on = 1;
        return;
    }
}
static void snd(int id, float vol, float pitch) { snd_pan(id, vol, pitch, 0); }

/* ---------------- bloklar ---------------- */
enum { AIR, GRASS, DIRT, STONE, COBBLE, SAND, GRAVEL, LOG, LEAVES, PLANKS, WATER, BEDROCK,
       COAL, IRON, GOLD, DIAMOND, GLASS, BRICK, SNOW, TNT, GLOW, BOOKS, WORKBENCH, FURNACE, FIRE, PORK, COOKED, STICK,
       FLINT, INGOT_I, INGOT_G, POWDER, APPLE, FSTEEL, TOOL0, TOOL_LAST = TOOL0 + 15,
       /* yeni bloklar sona eklenir: eski kayitlardaki kimlikler degismez */
       TALLGRASS, ROSE, DANDY, CACTUS, SANDSTONE, SBRICK, WOOL, SHEARS,
       BED, BED_LAST = BED + 7, /* yatak: +0..3 ayak ucu (yon), +4..7 bas ucu; envanterde yalnizca BED */
       WFLOW, WFLOW_LAST = WFLOW + 6, WFALL, /* akan su: seviye 1..7 ve dusen su (WATER = kaynak) */
       FARM, FARM_WET, WHEAT, WHEAT_LAST = WHEAT + 3, CARROT, CARROT_LAST = CARROT + 3,
       CHEST, CHEST_LAST = CHEST + 3, /* +yon */
       DOOR, DOOR_LAST = DOOR + 15,   /* +yon (0..3), +4 acik, +8 ust yari */
       OBSID, CRYOBS, NETHER, MAGMA, GOLDB, ROCK, DARKROCK, MOSS, FRAME, SEAL, PORTAL, ALTAR,
       HOE, SEEDS, WHEATI, BREAD, CARROTI, BUCKET, WBUCKET,
       ZPORTAL, KEYCORE, NB }; /* ZPORTAL: Zigher portal blogu, KEYCORE: anahtar cekirdegi (esya) */
#define TOOL(k,t) (TOOL0 + (k) * 4 + (t))
#define C1(r,g,b) {r,g,b,r,g,b,r,g,b}
static const struct { const char *n; u8 c[9]; float h; } BI[NB] = {
    {"HAVA", C1(0,0,0), 0},
    {"CIM", {98,160,60, 125,100,60, 121,85,55}, 0.6f},
    {"TOPRAK", C1(121,85,55), 0.5f},
    {"TAS", C1(125,125,125), 1.8f},
    {"KIRMA TAS", C1(100,100,100), 2.0f},
    {"KUM", C1(219,207,142), 0.5f},
    {"CAKIL", C1(136,126,126), 0.6f},
    {"ODUN", {160,130,80, 100,78,45, 160,130,80}, 1.5f},
    {"YAPRAK", C1(50,125,35), 0.2f},
    {"TAHTA", C1(170,135,80), 1.2f},
    {"SU", C1(50,90,220), 0},
    {"KAYA DIBI", C1(40,40,40), -1},
    {"KOMUR", C1(60,60,60), 2.5f},
    {"DEMIR CEVHERI", C1(205,165,135), 2.5f},
    {"ALTIN CEVHERI", C1(245,212,60), 2.8f},
    {"ELMAS", C1(80,230,220), 3.0f},
    {"CAM", C1(200,230,240), 0.3f},
    {"TUGLA", C1(150,70,55), 2.0f},
    {"KAR", C1(245,248,252), 0.3f},
    {"TNT", {200,60,50, 215,85,70, 200,60,50}, 0.0f},
    {"PARLAKTAS", C1(255,220,120), 0.5f},
    {"KITAPLIK", {170,135,80, 110,80,50, 170,135,80}, 1.2f},
    {"CALISMA MASASI", {170,135,80, 150,110,60, 170,135,80}, 1.5f},
    {"OCAK", C1(110,110,112), 2.5f},
    {"ATES", C1(255,150,30), 0},
    {"CIG ET", C1(235,140,140), 0},
    {"PISMIS ET", C1(150,85,45), 0},
    {"CUBUK", C1(126,92,48), 0},
    {"CAKMAK TASI", C1(80,82,90), 0},
    {"DEMIR KULCE", C1(200,200,208), 0},
    {"ALTIN KULCE", C1(240,200,60), 0},
    {"BARUT", C1(110,110,114), 0},
    {"ELMA", C1(205,35,35), 0},
    {"CAKMAK", C1(150,152,160), 0},
    {"TAHTA KAZMA", C1(160,122,66), 0},
    {"TAS KAZMA", C1(130,130,130), 0},
    {"DEMIR KAZMA", C1(224,224,228), 0},
    {"ELMAS KAZMA", C1(90,230,222), 0},
    {"TAHTA BALTA", C1(160,122,66), 0},
    {"TAS BALTA", C1(130,130,130), 0},
    {"DEMIR BALTA", C1(224,224,228), 0},
    {"ELMAS BALTA", C1(90,230,222), 0},
    {"TAHTA KUREK", C1(160,122,66), 0},
    {"TAS KUREK", C1(130,130,130), 0},
    {"DEMIR KUREK", C1(224,224,228), 0},
    {"ELMAS KUREK", C1(90,230,222), 0},
    {"TAHTA KILIC", C1(160,122,66), 0},
    {"TAS KILIC", C1(130,130,130), 0},
    {"DEMIR KILIC", C1(224,224,228), 0},
    {"ELMAS KILIC", C1(90,230,222), 0},
    {"UZUN CIM", C1(92,150,52), 0},
    {"KIRMIZI CICEK", C1(205,40,40), 0},
    {"SARI CICEK", C1(240,215,40), 0},
    {"KAKTUS", C1(50,130,50), 0.5f},
    {"KUM TASI", C1(214,200,140), 1.4f},
    {"TAS TUGLA", C1(125,125,125), 2.0f},
    {"YUN", C1(232,232,226), 0.7f},
    {"MAKAS", C1(200,200,208), 0},
    {"YATAK", C1(180,40,40), 0.3f},
    {"YATAK", C1(180,40,40), 0.3f},
    {"YATAK", C1(180,40,40), 0.3f},
    {"YATAK", C1(180,40,40), 0.3f},
    {"YATAK", C1(180,40,40), 0.3f},
    {"YATAK", C1(180,40,40), 0.3f},
    {"YATAK", C1(180,40,40), 0.3f},
    {"YATAK", C1(180,40,40), 0.3f},
    [WFLOW ... WFALL] = {"SU", C1(50,90,220), 0},
    [FARM] = {"TARLA", C1(110,76,50), 0.5f}, [FARM_WET] = {"TARLA", C1(80,54,36), 0.5f},
    [WHEAT ... WHEAT_LAST] = {"BUGDAY EKINI", C1(170,180,60), 0},
    [CARROT ... CARROT_LAST] = {"HAVUC EKINI", C1(80,160,50), 0},
    [CHEST ... CHEST_LAST] = {"SANDIK", C1(160,115,55), 1.5f},
    [DOOR ... DOOR_LAST] = {"KAPI", C1(160,122,70), 1.2f},
    [OBSID] = {"OBSIDYEN", C1(34,22,52), 9.0f}, [CRYOBS] = {"AGLAYAN OBSIDYEN", C1(70,30,120), 9.0f},
    [NETHER] = {"NETHERRACK", C1(115,45,45), 0.6f}, [MAGMA] = {"MAGMA", C1(180,80,25), 0.9f},
    [GOLDB] = {"ALTIN BLOGU", C1(245,205,60), 2.8f}, [ROCK] = {"KAYA", C1(122,124,128), 2.0f},
    [DARKROCK] = {"KARA KAYA", C1(60,62,68), 2.5f}, [MOSS] = {"YOSUNLU TOPRAK", C1(80,130,55), 0.6f},
    [FRAME] = {"MUHUR TASI", C1(84,86,92), -1}, [SEAL] = {"MUHURLU KAPI", C1(60,60,66), -1},
    [PORTAL] = {"KARA PORTAL", C1(8,0,14), -1}, [ALTAR] = {"SUNAK TASI", C1(120,122,126), -1},
    [HOE] = {"CAPA", C1(150,152,160), 0}, [SEEDS] = {"TOHUM", C1(120,170,60), 0},
    [WHEATI] = {"BUGDAY", C1(220,185,70), 0}, [BREAD] = {"EKMEK", C1(190,130,55), 0},
    [CARROTI] = {"HAVUC", C1(240,130,30), 0}, [BUCKET] = {"KOVA", C1(190,192,200), 0},
    [WBUCKET] = {"SU KOVASI", C1(70,120,230), 0},
    [ZPORTAL] = {"ZIGHER PORTALI", C1(150,60,230), -1}, [KEYCORE] = {"ANAHTAR CEKIRDEGI", C1(110,230,230), 0}
};

#define NW (WX * WY * WZ)
static u8 worlds[3][NW];   /* 0 = yeryuzu, 1 = karanlik dunya, 2 = Zigher; boyut 3 (VOID) worlds[1] bellegini kullanir */
static u8 *world = worlds[0];
static int cur_dim;
static signed char topy[WX * WZ];
static u8 hmap[WX * WZ];

static int inb(int x, int y, int z) { return x >= 0 && x < WX && y >= 0 && y < WY && z >= 0 && z < WZ; }
static u8 gb(int x, int y, int z) {
    if (y >= WY) return AIR;
    if (!inb(x, y, z)) return BEDROCK;
    return world[IDX(x, y, z)];
}
static int is_item(u8 b) { return (b >= PORK && b <= TOOL_LAST) || b == SHEARS || (b >= HOE && b <= WBUCKET) || b == KEYCORE; }
/* blok mu (dunyaya konabilir) yoksa esya mi */
static int is_block(u8 b) { return b != AIR && b < NB && !is_item(b); }
static int is_bed(u8 b) { return b >= BED && b <= BED_LAST; }
static int is_water(u8 b) { return b == WATER || (b >= WFLOW && b <= WFALL); }
static int is_crop(u8 b) { return b >= WHEAT && b <= CARROT_LAST; }
static int is_farm(u8 b) { return b == FARM || b == FARM_WET; }
static int is_chest(u8 b) { return b >= CHEST && b <= CHEST_LAST; }
static int is_door(u8 b) { return b >= DOOR && b <= DOOR_LAST; }
static int falls(u8 b) { return b == SAND || b == GRAVEL; }
#define BED_H 0.5625f
static const int BDX[4] = {1, -1, 0, 0}, BDZ[4] = {0, 0, 1, -1}; /* ayak ucundan bas ucuna */
static int is_plant(u8 b) { return b == TALLGRASS || b == ROSE || b == DANDY || is_crop(b); }
static int plant_ground(u8 b) { return b == GRASS || b == DIRT || b == SAND || b == MOSS; }
static int can_stay(u8 plant, u8 ground) { return is_crop(plant) ? is_farm(ground) : plant_ground(ground); }
/* tam kup olmayan, ayri mesh'lenen bloklar */
static int is_custom(u8 b) { return is_plant(b) || is_bed(b) || is_chest(b) || is_door(b) || b == ALTAR; }
/* mesh'i olmayan bloklar: muhur ve portal ozel olarak cizilir */
static int is_hidden(u8 b) { return b == SEAL || b == PORTAL; }
static int solid_b(u8 b) { return b != AIR && !is_water(b) && b != FIRE && !is_plant(b) && b != PORTAL && b != ZPORTAL; }
static int unbreakable(u8 b) { return b == BEDROCK || b == FRAME || b == SEAL || b == PORTAL || b == ALTAR || b == ZPORTAL; }
static int blocks_light(u8 b) { return b != AIR && !is_water(b) && b != GLASS && b != FIRE && !is_custom(b) && !is_hidden(b) && b != ZPORTAL; }
/* arkasini tamamen kapatan blok (gorunurluk hesabi icin) */
static int opaque_b(u8 b) { return blocks_light(b) && b != LEAVES; }
/* blogun dolu kismi (hucre icinde 0..1): carpisma, secim ve kamera bunu kullanir */
static void block_box(u8 b, float *q) { /* q: x0 y0 z0 x1 y1 z1 */
    q[0] = q[1] = q[2] = 0; q[3] = q[4] = q[5] = 1;
    if (is_bed(b)) q[4] = BED_H;
    else if (is_chest(b)) { q[0] = q[2] = 1.0f / 16; q[3] = q[5] = 15.0f / 16; q[4] = 14.0f / 16; }
    else if (b == ALTAR) { q[0] = q[2] = 3.0f / 16; q[3] = q[5] = 13.0f / 16; q[4] = 9.0f / 16; }
    else if (is_door(b)) {
        int d = (b - DOOR) & 3, open = (b - DOOR) & 4;
        static const int CL[4] = {0, 1, 2, 3}, OP[4] = {2, 3, 1, 0}; /* 0: x-, 1: x+, 2: z-, 3: z+ */
        int side = open ? OP[d] : CL[d];
        if (side == 0) q[3] = 3.0f / 16;
        else if (side == 1) q[0] = 13.0f / 16;
        else if (side == 2) q[5] = 3.0f / 16;
        else q[2] = 13.0f / 16;
    }
}

/* ---------------- dokular: kodla uretilen 16x16 piksel sanati (128x128 atlas) ---------------- */
#define ATW 128
#define ATH 256
static u32 __attribute__((aligned(16))) atlas[ATW * ATH];
enum { T_GRASS_T, T_GRASS_S, T_DIRT, T_STONE, T_COBBLE, T_SAND, T_GRAVEL, T_LOG_S, T_LOG_T, T_LEAVES,
       T_PLANKS, T_WATER, T_BEDROCK, T_COAL, T_IRON, T_GOLD, T_DIAM, T_GLASS, T_BRICK, T_SNOW,
       T_TNT_S, T_TNT_T, T_TNT_B, T_GLOW, T_BOOKS, T_PORK, T_COOKED, T_STICK, T_CRACK,
       T_TOOL = 38, T_BENCH_T = 54, T_BENCH_S, T_FURN_T, T_FURN_S, T_FIRE, T_FLINT, T_INGOT_I, T_INGOT_G,
       T_POWDER, T_APPLE, T_FSTEEL,
       T_TALLGRASS, T_ROSE, T_DANDY, T_CACT_S, T_CACT_T, T_SANDST_S, T_SANDST_T, T_SBRICK,
       T_WOOL, T_SHEARS, T_BED_TF, T_BED_TH, T_BED_SF, T_BED_SH, T_BED_ICON,
       T_FARM_D, T_FARM_W, T_WHEAT, T_CARROT = T_WHEAT + 4, T_CHEST_T = T_CARROT + 4, T_CHEST_S, T_CHEST_F,
       T_DOOR_LO, T_DOOR_HI, T_DOOR_ICON, T_OBSID, T_CRYOBS, T_NETHER, T_MAGMA, T_GOLDB, T_ROCK, T_DARKROCK,
       T_MOSS, T_FRAME, T_ALTAR, T_HOE, T_SEEDS, T_WHEATI, T_BREAD, T_CARROTI, T_BUCKET, T_WBUCKET, T_ZPORTAL, T_KEYCORE, T_END };
_Static_assert(T_END <= 128, "doku atlasi 128 karo alir");

/* blok -> {ust, yan, alt} doku */
static const u8 TILE[NB][3] = {
    {0,0,0},
    {T_GRASS_T, T_GRASS_S, T_DIRT}, {T_DIRT,T_DIRT,T_DIRT}, {T_STONE,T_STONE,T_STONE}, {T_COBBLE,T_COBBLE,T_COBBLE},
    {T_SAND,T_SAND,T_SAND}, {T_GRAVEL,T_GRAVEL,T_GRAVEL}, {T_LOG_T, T_LOG_S, T_LOG_T}, {T_LEAVES,T_LEAVES,T_LEAVES},
    {T_PLANKS,T_PLANKS,T_PLANKS}, {T_WATER,T_WATER,T_WATER}, {T_BEDROCK,T_BEDROCK,T_BEDROCK},
    {T_COAL,T_COAL,T_COAL}, {T_IRON,T_IRON,T_IRON}, {T_GOLD,T_GOLD,T_GOLD}, {T_DIAM,T_DIAM,T_DIAM},
    {T_GLASS,T_GLASS,T_GLASS}, {T_BRICK,T_BRICK,T_BRICK}, {T_SNOW,T_SNOW,T_SNOW},
    {T_TNT_T, T_TNT_S, T_TNT_B}, {T_GLOW,T_GLOW,T_GLOW}, {T_PLANKS, T_BOOKS, T_PLANKS},
    {T_BENCH_T, T_BENCH_S, T_PLANKS}, {T_FURN_T, T_FURN_S, T_FURN_T}, {T_FIRE, T_FIRE, T_FIRE},
    [TALLGRASS] = {T_TALLGRASS, T_TALLGRASS, T_TALLGRASS}, [ROSE] = {T_ROSE, T_ROSE, T_ROSE},
    [DANDY] = {T_DANDY, T_DANDY, T_DANDY}, [CACTUS] = {T_CACT_T, T_CACT_S, T_CACT_T},
    [SANDSTONE] = {T_SANDST_T, T_SANDST_S, T_SANDST_T}, [SBRICK] = {T_SBRICK, T_SBRICK, T_SBRICK}, [WOOL] = {T_WOOL, T_WOOL, T_WOOL},
    [BED + 0] = {T_BED_TF, T_BED_SF, T_PLANKS},
    [BED + 1] = {T_BED_TF, T_BED_SF, T_PLANKS},
    [BED + 2] = {T_BED_TF, T_BED_SF, T_PLANKS},
    [BED + 3] = {T_BED_TF, T_BED_SF, T_PLANKS},
    [BED + 4] = {T_BED_TH, T_BED_SH, T_PLANKS},
    [BED + 5] = {T_BED_TH, T_BED_SH, T_PLANKS},
    [BED + 6] = {T_BED_TH, T_BED_SH, T_PLANKS},
    [BED + 7] = {T_BED_TH, T_BED_SH, T_PLANKS},
    [WFLOW ... WFALL] = {T_WATER, T_WATER, T_WATER},
    [FARM] = {T_FARM_D, T_DIRT, T_DIRT}, [FARM_WET] = {T_FARM_W, T_DIRT, T_DIRT},
    [WHEAT + 0] = {T_WHEAT+0, T_WHEAT+0, T_WHEAT+0}, [WHEAT + 1] = {T_WHEAT+1, T_WHEAT+1, T_WHEAT+1},
    [WHEAT + 2] = {T_WHEAT+2, T_WHEAT+2, T_WHEAT+2}, [WHEAT + 3] = {T_WHEAT+3, T_WHEAT+3, T_WHEAT+3},
    [CARROT + 0] = {T_CARROT+0, T_CARROT+0, T_CARROT+0}, [CARROT + 1] = {T_CARROT+1, T_CARROT+1, T_CARROT+1},
    [CARROT + 2] = {T_CARROT+2, T_CARROT+2, T_CARROT+2}, [CARROT + 3] = {T_CARROT+3, T_CARROT+3, T_CARROT+3},
    [CHEST ... CHEST_LAST] = {T_CHEST_T, T_CHEST_S, T_CHEST_T},
    [DOOR ... DOOR + 7] = {T_DOOR_LO, T_DOOR_LO, T_DOOR_LO}, [DOOR + 8 ... DOOR_LAST] = {T_DOOR_HI, T_DOOR_HI, T_DOOR_HI},
    [OBSID] = {T_OBSID, T_OBSID, T_OBSID}, [CRYOBS] = {T_CRYOBS, T_CRYOBS, T_CRYOBS},
    [NETHER] = {T_NETHER, T_NETHER, T_NETHER}, [MAGMA] = {T_MAGMA, T_MAGMA, T_MAGMA},
    [GOLDB] = {T_GOLDB, T_GOLDB, T_GOLDB}, [ROCK] = {T_ROCK, T_ROCK, T_ROCK},
    [DARKROCK] = {T_DARKROCK, T_DARKROCK, T_DARKROCK}, [MOSS] = {T_MOSS, T_DIRT, T_DIRT},
    [FRAME] = {T_FRAME, T_FRAME, T_FRAME}, [SEAL] = {T_FRAME, T_FRAME, T_FRAME},
    [PORTAL] = {T_OBSID, T_OBSID, T_OBSID}, [ALTAR] = {T_ALTAR, T_ROCK, T_ROCK},
    [ZPORTAL] = {T_ZPORTAL, T_ZPORTAL, T_ZPORTAL},
};
static int item_tile(u8 id) {
    switch (id) {
    case PORK: return T_PORK;      case COOKED: return T_COOKED;  case STICK: return T_STICK;
    case FLINT: return T_FLINT;    case INGOT_I: return T_INGOT_I; case INGOT_G: return T_INGOT_G;
    case POWDER: return T_POWDER;  case APPLE: return T_APPLE;    case FSTEEL: return T_FSTEEL;
    case SHEARS: return T_SHEARS;
    case HOE: return T_HOE;        case SEEDS: return T_SEEDS;   case WHEATI: return T_WHEATI;
    case BREAD: return T_BREAD;    case CARROTI: return T_CARROTI;
    case BUCKET: return T_BUCKET;  case WBUCKET: return T_WBUCKET;
    case KEYCORE: return T_KEYCORE;
    }
    return T_TOOL + (id - TOOL0);
}
static void tile_uv(int t, float u, float v, float *U, float *V) {
    *U = ((t & 7) * 16 + 0.04f + u * 15.92f) * (1.0f / ATW);
    *V = ((t >> 3) * 16 + 0.04f + v * 15.92f) * (1.0f / ATH);
}
static void face_uvp(int f, const int *p, int tile, float *U, float *V) {
    float u, v;
    switch (f) {
    case 0: u = 1 - p[2]; v = 1 - p[1]; break;
    case 1: u = p[2];     v = 1 - p[1]; break;
    case 2: case 3: u = p[0]; v = p[2]; break;
    case 4: u = p[0];     v = 1 - p[1]; break;
    default: u = 1 - p[0]; v = 1 - p[1]; break;
    }
    tile_uv(tile, u, v, U, V);
}

static float tz(int t, int x, int y) {
    u32 h = (u32)(t * 7919 + 13) * 374761393u + (u32)(x + 100) * 668265263u + (u32)(y + 100) * 2147483629u;
    h = (h ^ (h >> 13)) * 1274126177u; h ^= h >> 16;
    return (h & 0xFFFF) / 65535.0f;
}
static float tvn(int t, float x, float y) {
    x *= 0.25f; y *= 0.25f;
    int ix = (int)floorf(x), iy = (int)floorf(y);
    float fx = sm(x - ix), fy = sm(y - iy);
    return lerp(lerp(tz(t, ix, iy), tz(t, ix + 1, iy), fx), lerp(tz(t, ix, iy + 1), tz(t, ix + 1, iy + 1), fx), fy);
}
static u32 col3(int r, int g, int b, float m, int a) {
    int R = (int)(r * m), G = (int)(g * m), B = (int)(b * m);
    R = R < 0 ? 0 : (R > 255 ? 255 : R);
    G = G < 0 ? 0 : (G > 255 ? 255 : G);
    B = B < 0 ? 0 : (B > 255 ? 255 : B);
    return RGBA(R, G, B, a);
}
static u32 stone_px(int t, int x, int y) {
    float m = 0.74f + tz(t, x, y) * 0.2f + tvn(t + 50, x, y) * 0.3f;
    return col3(128, 128, 128, m, 255);
}
static u32 tool_px(int kind, int tier, int x, int y) {
    static const u8 TC[4][3] = {{160,122,66}, {130,130,130}, {224,224,228}, {90,230,222}};
    float px = x + 0.5f, py = y + 0.5f;
    float u = (px - py + 12) * 0.7071f, w = (px + py - 16) * 0.7071f, aw = fabsf(w);
    int head = 0, hand = 0;
    switch (kind) {
    case 0: {
        float dx = px - 6, dy = py - 10, r = sqrtf(dx * dx + dy * dy), uu = (dx - dy) * 0.7071f;
        head = r >= 5.0f && r <= 7.3f && uu >= 0.45f * r;
        hand = aw < 0.75f && u >= 0.5f && u <= 12.5f; break; }
    case 1:
        head = u >= 7.4f && u <= 12.4f && w >= -0.9f && w <= 1.8f + 3.2f * sinf(PI * (u - 7.4f) / 5.0f);
        hand = aw < 0.75f && u >= 0.5f && u <= 12.8f; break;
    case 2: {
        float a = (u - 12.0f) / 3.4f, b = w / 2.3f;
        head = a * a + b * b <= 1.0f;
        hand = aw < 0.75f && u >= 0.5f && u <= 10.0f; break; }
    case 3:
        head = u >= 5.5f && u <= 15.6f && aw <= 1.15f * (1 - (u - 5.5f) / 12.0f) + 0.15f;
        hand = (aw < 0.75f && u >= 0.8f && u < 4.4f) || (u >= 4.4f && u <= 5.5f && aw <= 3.0f); break;
    default:
        hand = aw < 0.75f && u >= 1.5f && u <= 13.5f; break;
    }
    float n = tz(40 + kind, x, y);
    if (head) return col3(TC[tier][0], TC[tier][1], TC[tier][2], 0.85f + n * 0.2f + (w > 0.5f ? 0.1f : (w < -0.5f ? -0.15f : 0)), 255);
    if (hand) return col3(126, 92, 48, 0.85f + n * 0.25f, 255);
    return 0;
}
static u32 cobble_px(int t, int x, int y) {
    float n = tz(t, x, y);
    int row = y / 5, off = (row & 1) * 2, cx = (x + off) / 5;
    if (y % 5 == 4 || (x + off) % 5 == 4) return col3(70, 70, 70, 0.9f + n * 0.2f, 255);
    return col3(125, 125, 125, 0.72f + tz(t, cx, row) * 0.45f + n * 0.12f, 255);
}
/* v4 karolari: tarim, sandik, kapi, harabe ve magara dokulari */
static u32 tile_px2(int t, int x, int y) {
    float n = tz(t, x, y), bl = tvn(t + 30, x, y);
    if (t == T_FARM_D || t == T_FARM_W) {
        float m = (t == T_FARM_W ? 0.55f : 0.86f) + n * 0.2f;
        if (x % 4 == 0) m *= 0.66f; else if (x % 4 == 2) m *= 1.14f;
        return col3(121, 86, 58, m, 255);
    }
    if (t >= T_WHEAT && t < T_WHEAT + 4) {
        int s = t - T_WHEAT, top = 16 - (5 + s * 3);
        int c = x % 3, st = x / 3; /* bes sap */
        if (x >= 15) return 0;
        int h = top + (int)(tz(t, st, 7) * 3);
        if (y < h) return 0;
        int head = s >= 2 && y < h + 5;
        if (head) { if (c == 1 || ((y + st) & 1)) { return s == 3 ? col3(226, 190, 70, 0.8f + n * 0.35f, 255) : col3(150, 175, 60, 0.85f + n * 0.3f, 255); } return 0; }
        if (c != 1) return 0;
        return s == 3 ? col3(190, 165, 60, 0.8f + n * 0.3f, 255) : col3(70 + s * 25, 150 + s * 8, 45, 0.8f + n * 0.35f, 255);
    }
    if (t >= T_CARROT && t < T_CARROT + 4) {
        int s = t - T_CARROT, top = 16 - (5 + s * 3);
        if (s == 3 && y >= 12) { int st = (x + 1) / 5, cx = st * 5 + 1; int w = (15 - y) / 2 + 0; if (abs(x - cx - 1) <= w) return col3(240, 128, 28, 0.85f + n * 0.25f, 255); return 0; }
        int cl = x % 5, h = top + (int)(tz(t, x / 5, 9) * 3);
        if (y < h || x >= 15) return 0;
        int leaf = cl == 2 || (((y + x) & 1) == 0 && (cl == 1 || cl == 3)) || (y < h + 3 && ((x + y) % 3 == 0));
        return leaf ? col3(60, 150, 42, 0.75f + n * 0.45f, 255) : 0;
    }
    if (t == T_CHEST_T || t == T_CHEST_S || t == T_CHEST_F) {
        if (x == 0 || x == 15 || y == 0 || y == 15) return col3(62, 40, 18, 0.9f + n * 0.2f, 255);
        if (t != T_CHEST_T && y == 5) return col3(55, 35, 16, 1.0f, 255); /* kapak ayrimi */
        if (t == T_CHEST_F && x >= 6 && x <= 9 && y >= 3 && y <= 8) {
            if (x >= 7 && x <= 8 && y >= 6 && y <= 7) return col3(60, 60, 60, 1, 255);
            return col3(215, 215, 195, 0.8f + n * 0.25f, 255);
        }
        return col3(168, 118, 52, 0.82f + n * 0.14f + ((y / 4) & 1) * 0.1f, 255);
    }
    if (t == T_DOOR_LO || t == T_DOOR_HI) {
        if (x <= 1 || x >= 14 || (t == T_DOOR_HI && y <= 1) || (t == T_DOOR_LO && y >= 14)) return col3(104, 74, 38, 0.9f + n * 0.18f, 255);
        if (t == T_DOOR_HI && y >= 3 && y <= 10 && ((x >= 3 && x <= 6) || (x >= 9 && x <= 12))) {
            if (y == 6 || y == 7) return col3(104, 74, 38, 1.0f, 255);
            return 0; /* pencere */
        }
        if (t == T_DOOR_LO && x >= 11 && x <= 12 && y >= 2 && y <= 3) return col3(70, 70, 76, 1.0f, 255); /* tokmak */
        if (t == T_DOOR_LO && (y == 7 || x == 7 || x == 8)) return col3(126, 92, 48, 0.9f + n * 0.15f, 255);
        return col3(168, 128, 72, 0.85f + n * 0.14f + ((x / 3) & 1) * 0.08f, 255);
    }
    if (t == T_DOOR_ICON) {
        if (x < 4 || x > 11) return 0;
        if (x == 4 || x == 11 || y == 0 || y == 15 || y == 8) return col3(96, 68, 34, 1.0f, 255);
        if (y >= 2 && y <= 5 && (x == 6 || x == 7 || x == 9)) return col3(160, 200, 220, 1.0f, 255);
        if (x == 9 && y == 10) return col3(60, 60, 66, 1.0f, 255);
        return col3(172, 132, 76, 0.85f + n * 0.2f, 255);
    }
    if (t == T_OBSID || t == T_CRYOBS) {
        if (t == T_CRYOBS && tvn(t, x * 1.6f, y * 0.7f) > 0.63f) return col3(160, 60, 235, 0.8f + n * 0.4f, 255);
        float m = 0.6f + n * 0.4f + bl * 0.5f;
        if (n > 0.92f) return col3(100, 70, 150, 1.0f, 255);
        return col3(30, 20, 46, m, 255);
    }
    if (t == T_NETHER) { float m = 0.62f + n * 0.4f + bl * 0.45f; if (tvn(t + 9, x * 1.3f, y * 1.3f) < 0.35f) m *= 0.62f; return col3(118, 46, 46, m, 255); }
    if (t == T_MAGMA) {
        float a = fabsf(tvn(t, x * 1.2f, y * 1.2f) - 0.5f);
        if (a < 0.07f) return col3(255, 160 + (int)(n * 60), 40, 1.0f, 255);
        if (a < 0.13f) return col3(190, 70, 20, 0.9f + n * 0.2f, 255);
        return col3(82, 34, 24, 0.75f + n * 0.4f, 255);
    }
    if (t == T_GOLDB) {
        if (x == 0 || y == 0) return col3(255, 236, 140, 1.0f, 255);
        if (x == 15 || y == 15) return col3(180, 135, 30, 1.0f, 255);
        return col3(245, 202, 56, 0.9f + n * 0.12f + (((x + y) % 7) == 0 ? 0.12f : 0), 255);
    }
    if (t == T_ROCK) { float m = 0.72f + bl * 0.45f + n * 0.14f; if (fabsf(tvn(t + 5, x * 0.8f, y * 1.4f) - 0.5f) < 0.035f) m *= 0.68f; return col3(120, 124, 130, m, 255); }
    if (t == T_DARKROCK) { float m = 0.62f + bl * 0.5f + n * 0.18f; if (fabsf(tvn(t + 5, x * 1.2f, y * 0.9f) - 0.5f) < 0.05f) return col3(18, 18, 22, 1.0f, 255); return col3(64, 66, 74, m, 255); }
    if (t == T_MOSS) { float m = 0.65f + bl * 0.45f + n * 0.25f; return tvn(t + 3, x * 1.5f, y * 1.5f) > 0.6f ? col3(58, 98, 44, m, 255) : col3(88, 136, 56, m, 255); }
    if (t == T_FRAME) { /* iri koyu tas bloklar */
        int row = y / 8, jx = row ? 11 : 4;
        if (y % 8 == 7 || x == jx) return col3(46, 48, 54, 0.9f + n * 0.2f, 255);
        return col3(86, 90, 98, 0.8f + bl * 0.3f + n * 0.12f + ((y % 8) == 0 ? 0.14f : 0), 255);
    }
    if (t == T_ALTAR) { /* ustunde elmas oymasi olan tas */
        int d = abs(x * 2 - 15) + abs(y * 2 - 15);
        if (d >= 8 && d <= 11) return col3(90, 215, 225, 0.8f + n * 0.3f, 255);
        return col3(122, 124, 130, 0.76f + bl * 0.3f + n * 0.14f, 255);
    }
    if (t == T_HOE) {
        float u = (x - y + 12) * 0.7071f, w = (x + y + 1 - 16) * 0.7071f;
        if (u >= 10.2f && u <= 12.8f && w >= -4.6f && w <= 0.8f) return col3(200, 202, 212, 0.85f + n * 0.25f, 255);
        if (fabsf(w) < 0.75f && u >= 0.5f && u <= 11.5f) return col3(126, 92, 48, 0.85f + n * 0.25f, 255);
        return 0;
    }
    if (t == T_SEEDS) {
        static const u8 P[7][2] = {{4,5},{9,4},{12,8},{6,9},{3,12},{10,12},{8,7}};
        for (int i = 0; i < 7; i++) { int dx = x - P[i][0], dy = y - P[i][1]; if (dx >= 0 && dx <= 1 && dy >= 0 && dy <= 1) return col3(i & 1 ? 150 : 100, i & 1 ? 180 : 150, 50, dy ? 0.8f : 1.1f, 255); }
        return 0;
    }
    if (t == T_WHEATI) {
        float u = (x - y + 15) * 0.5f, w = x + y - 15;
        if (fabsf(w) <= 1 && u >= 0 && u <= 8) return col3(180, 145, 50, 0.9f + n * 0.2f, 255);
        if (u > 6 && u <= 14.5f && fabsf(w) <= 4.5f - fabsf(u - 10.5f) * 0.7f && ((x + y * 3) % 4 != 0)) return col3(232, 196, 74, 0.8f + n * 0.35f, 255);
        return 0;
    }
    if (t == T_BREAD) {
        float u = (x - y) * 0.7071f, w = (x + y - 15) * 0.7071f, e = u * u / 56.0f + w * w / 14.0f;
        if (e > 1) return 0;
        if (e > 0.72f) return col3(120, 76, 30, 0.9f + n * 0.2f, 255);
        if (fabsf(fmodf(u + 20.0f, 4.0f) - 2.0f) < 0.6f && w < 0.5f) return col3(236, 190, 110, 1.0f, 255);
        return col3(194, 134, 58, 0.85f + n * 0.25f, 255);
    }
    if (t == T_CARROTI) {
        float u = (x - y + 15) * 0.7071f, w = (x + y - 15) * 0.7071f;
        if (u >= 1 && u <= 14 && fabsf(w) <= (u - 1) * 0.24f) return col3(240, 128, 28, (((int)u % 3) == 0 ? 0.72f : 0.92f) + n * 0.15f, 255);
        if (x >= 11 && y <= 4 && ((x + y) % 2 == 0 || x == 12 || y == 2)) return col3(60, 160, 44, 0.85f + n * 0.3f, 255);
        return 0;
    }
    if (t == T_BUCKET || t == T_WBUCKET) {
        int inset = (y - 4) / 3;
        if (y >= 1 && y < 4 && ((x == 3 + (3 - y) || x == 12 - (3 - y)) || (y == 1 && x >= 5 && x <= 10))) return col3(150, 152, 160, 1.0f, 255);
        if (y < 4 || y > 14 || x < 2 + inset || x > 13 - inset) return 0;
        if (y <= 5 && x > 2 + inset && x < 13 - inset) return t == T_WBUCKET ? col3(55, 105, 235, 0.9f + n * 0.2f, 255) : col3(70, 72, 80, 1.0f, 255);
        float m = x < 6 ? 1.12f : (x > 10 ? 0.72f : 0.92f);
        return col3(196, 198, 208, m + n * 0.06f, 255);
    }
    if (t == T_ZPORTAL) { /* mor-pembe girdap */
        float dx = x - 7.5f, dy = y - 7.5f, a = atan2f(dy, dx), d = sqrtf(dx * dx + dy * dy);
        float w = 0.5f + 0.5f * sinf(a * 3.0f + d * 0.8f);
        return col3((int)(150 + w * 80), (int)(40 + w * 50), 235, 0.55f + w * 0.6f + n * 0.25f, 255);
    }
    if (t == T_KEYCORE) { /* anahtar cekirdegi: obsidyen halka, elmas katman, parlayan mor cekirdek */
        float dx = x - 7.5f, dy = y - 7.5f, d = fabsf(dx) + fabsf(dy);
        if (d > 7.5f) return 0;
        if (d > 6.0f) return col3(40, 24, 66, 0.9f + n * 0.3f, 255);
        if (d > 4.2f) return col3(80, 230, 220, 0.8f + n * 0.3f + (dx + dy < 0 ? 0.25f : -0.1f), 255);
        if (d > 2.0f) return col3(150, 70, 240, 0.9f + n * 0.2f, 255);
        return col3(255, 240, 255, 1.0f, 255);
    }
    return 0;
}
static u32 tile_px(int t, int x, int y) {
    if (t >= T_FARM_D) return tile_px2(t, x, y);
    float n = tz(t, x, y), n2 = tz(t + 70, x / 2, y / 2), bl = tvn(t + 30, x, y);
    switch (t) {
    case T_GRASS_T: return col3(92, 150, 52, 0.72f + n * 0.25f + bl * 0.3f, 255);
    case T_GRASS_S: {
        int edge = 3 + (tz(t, x, 99) > 0.55f ? 1 : 0) + (tz(t, x, 98) > 0.8f ? 1 : 0);
        if (y < edge) return col3(92, 150, 52, 0.72f + n * 0.3f, 255);
        return col3(121, 86, 58, 0.76f + n * 0.3f + bl * 0.15f, 255); }
    case T_DIRT: {
        float m = 0.76f + n * 0.28f + bl * 0.2f;
        if (n2 > 0.93f) return col3(140, 140, 140, m, 255);
        return col3(121, 86, 58, m, 255); }
    case T_STONE: return stone_px(t, x, y);
    case T_COBBLE: {
        int row = y / 5, off = (row & 1) * 2, cx = (x + off) / 5;
        if (y % 5 == 4 || (x + off) % 5 == 4) return col3(70, 70, 70, 0.9f + n * 0.2f, 255);
        return col3(125, 125, 125, 0.72f + tz(t, cx, row) * 0.45f + n * 0.12f, 255); }
    case T_SAND: return col3(222, 208, 144, 0.85f + n * 0.14f + bl * 0.1f, 255);
    case T_GRAVEL: return col3(138, 128, 126, 0.62f + n2 * 0.5f + n * 0.25f, 255);
    case T_LOG_S: return col3(104, 80, 48, 0.6f + tz(t, x, 0) * 0.5f + n * 0.14f, 255);
    case T_LOG_T: {
        if (x < 1 || x > 14 || y < 1 || y > 14) return col3(104, 80, 48, 0.7f + n * 0.4f, 255);
        float dx = x - 7.5f, dy = y - 7.5f, d = sqrtf(dx * dx + dy * dy);
        int ring = (int)(d * 0.9f) & 1;
        return ring ? col3(175, 140, 88, 0.9f + n * 0.15f, 255) : col3(148, 114, 68, 0.9f + n * 0.15f, 255); }
    case T_LEAVES: {
        float m = 0.45f + n * 0.7f + bl * 0.3f;
        if (n2 > 0.86f) m *= 0.45f;
        return col3(52, 128, 34, m, 255); }
    case T_PLANKS: {
        int row = y / 4, jx = (row & 1) ? 5 : 11;
        if (y % 4 == 3 || x == jx) return col3(110, 82, 44, 0.9f + n * 0.15f, 255);
        return col3(172, 136, 82, 0.86f + tz(t, x / 4, row) * 0.22f + n * 0.1f, 255); }
    case T_WATER: {
        float w = sinf(x * 0.9f + y * 0.45f) * 0.5f + sinf(y * 1.1f - x * 0.3f) * 0.5f;
        return col3(46, 90, 215, 0.88f + w * 0.1f + n * 0.06f, 255); }
    case T_BEDROCK: {
        float m = 0.35f + n * 0.9f;
        if (n2 > 0.6f) m += 0.25f;
        return col3(85, 85, 85, m, 255); }
    case T_COAL: case T_IRON: case T_GOLD: case T_DIAM: {
        static const u8 OC[4][3] = {{28,28,30}, {214,172,142}, {245,210,60}, {86,228,220}};
        int k = t - T_COAL, hit = 0;
        for (int i = 0; i < 4; i++) {
            int cx = 2 + (int)(tz(t, i, 200) * 12), cy = 2 + (int)(tz(t, i, 201) * 12);
            int dx = x - cx, dy = y - cy;
            if (dx * dx + dy * dy <= 4 + (i & 1) && tz(t + 1, x, y) > 0.08f) hit = 1;
        }
        if (hit) return col3(OC[k][0], OC[k][1], OC[k][2], 0.85f + n * 0.3f, 255);
        return stone_px(t, x, y); }
    case T_GLASS:
        if (x == 0 || y == 0 || x == 15 || y == 15) return RGBA(215, 238, 248, 255);
        if ((x == y && x > 1 && x < 6) || (x == y + 1 && x > 2 && x < 6)) return RGBA(255, 255, 255, 170);
        return RGBA(200, 230, 240, 60);
    case T_BRICK: {
        int row = y / 4, off = (row & 1) * 4, cx = (x + off) / 8;
        if (y % 4 == 3 || (x + off) % 8 == 7) return col3(185, 180, 170, 0.9f + n * 0.15f, 255);
        return col3(150, 70, 55, 0.76f + tz(t, cx, row) * 0.3f + n * 0.12f, 255); }
    case T_SNOW: return col3(246, 249, 253, 0.96f + n * 0.04f - (n2 > 0.93f ? 0.06f : 0), 255);
    case T_TNT_S: {
        if (y >= 4 && y <= 10) {
            int gx = x - 2, gy = y - 5;
            if (gy >= 0 && gy < 5 && gx >= 0 && gx < 11 && (gx % 4) < 3) {
                static const int L3[3] = {29, 23, 29}; /* T N T */
                if ((GL[L3[gx / 4]] >> (14 - (gy * 3 + gx % 4))) & 1) return RGBA(40, 40, 40, 255);
            }
            return col3(228, 222, 206, 0.92f + n * 0.12f, 255);
        }
        if (y == 3 || y == 11) return col3(120, 30, 25, 1.0f, 255);
        return col3(204, 54, 44, 0.85f + n * 0.2f, 255); }
    case T_TNT_T:
        if (x >= 5 && x <= 10 && y >= 5 && y <= 10) return col3(70, 70, 70, 0.8f + n * 0.4f, 255);
        return col3(204, 54, 44, 0.85f + n * 0.2f, 255);
    case T_TNT_B: return col3(204, 54, 44, 0.7f + n * 0.2f, 255);
    case T_GLOW: return col3(255, 200, 100, 0.55f + n2 * 0.7f + n * 0.2f, 255);
    case T_BOOKS: {
        static const u8 PB[5][3] = {{150,40,40}, {40,90,150}, {50,130,60}, {140,100,40}, {110,60,130}};
        if (y == 0 || y == 7 || y == 8 || y == 15) return col3(172, 136, 82, 0.85f + n * 0.2f, 255);
        int shelf = y < 8 ? 0 : 1, pi = (int)(tz(t, x / 2 + shelf * 5, 5) * 5) % 5;
        float m = 0.8f + (((y + shelf) & 3) == 1 ? 0.2f : 0.0f) + n * 0.12f - (x & 1) * 0.12f;
        return col3(PB[pi][0], PB[pi][1], PB[pi][2], m, 255); }
    case T_PORK: case T_COOKED: {
        float dx = (x - 7.5f) / 6.2f, dy = (y - 8.0f) / 4.6f, d = dx * dx + dy * dy;
        int cook = t == T_COOKED;
        if (d > 1.0f) return 0;
        if (d > 0.72f) return cook ? col3(110, 60, 30, 1.0f, 255) : col3(200, 100, 105, 1.0f, 255);
        if (cook) return col3(160, 92, 50, (((x + y) & 3) == 0 ? 0.78f : 1.0f) * (0.9f + n * 0.2f), 255);
        if (d > 0.45f && (x + y) % 5 == 0) return col3(250, 235, 235, 1.0f, 255);
        return col3(236, 142, 146, 0.9f + n * 0.2f, 255); }
    case T_BENCH_T:
        if (x == 0 || y == 0 || x == 15 || y == 15 || x == 7 || x == 8 || y == 7 || y == 8) return col3(96, 66, 34, 0.9f + n * 0.2f, 255);
        return col3(172, 136, 82, 0.86f + n * 0.2f, 255);
    case T_BENCH_S:
        if (y < 3 || y > 12 || x == 0 || x == 15) return col3(96, 66, 34, 0.9f + n * 0.2f, 255);
        if (x >= 3 && x <= 7 && y >= 5 && y <= 6) return col3(190, 190, 200, 1.0f, 255);
        if (x >= 3 && x <= 4 && y >= 7 && y <= 10) return col3(120, 80, 40, 1.0f, 255);
        if (x >= 9 && x <= 13 && y >= 5 && y <= 6) return col3(120, 120, 130, 1.0f, 255);
        if (x == 11 && y >= 7 && y <= 11) return col3(120, 80, 40, 1.0f, 255);
        return col3(172, 136, 82, 0.86f + n * 0.2f, 255);
    case T_FURN_T:
        if (x >= 4 && x <= 11 && y >= 4 && y <= 11) return col3(35, 35, 38, 0.9f + n * 0.3f, 255);
        return cobble_px(t, x, y);
    case T_FURN_S:
        if (x >= 3 && x <= 12 && y >= 8 && y <= 13) {
            if (y == 13) return col3(200, 90, 30, 0.8f + n * 0.5f, 255);
            if (y == 10 && (x & 1)) return col3(60, 60, 64, 1.0f, 255);
            return col3(24, 24, 26, 0.9f + n * 0.3f, 255);
        }
        if (x >= 4 && x <= 11 && y >= 3 && y <= 4) return col3(30, 30, 32, 1.0f, 255);
        return cobble_px(t, x, y);
    case T_FIRE: {
        float hgt = (6.0f + tz(t, x, 7) * 8.0f) * (1.0f - fabsf(x - 7.5f) / 11.0f);
        int dy = 15 - y;
        if (dy < hgt - tz(t, x, y) * 2.5f) {
            if (dy < hgt * 0.3f) return RGBA(255, 244, 150, 240);
            if (dy < hgt * 0.65f) return RGBA(255, 170, 40, 235);
            return RGBA(230, 70, 20, 225);
        }
        return 0; }
    case T_FLINT: {
        float dx = x - 7.5f, dy = y - 8.5f;
        if (fabsf(dx) * 0.85f + fabsf(dy) * 0.7f > 5.2f - n * 0.8f) return 0;
        float m = 0.8f + n * 0.3f;
        if (dx + dy < -2.5f) m += 0.35f;
        if (dx + dy > 3.5f) m -= 0.25f;
        return col3(104, 108, 120, m, 255); }
    case T_INGOT_I: case T_INGOT_G: {
        int g = t == T_INGOT_G;
        int top = (y >= 5 && y <= 7 && x >= 4 + (7 - y) && x < 12 + (7 - y));
        int front = (y >= 8 && y <= 10 && x >= 4 && x < 12);
        int side = (x >= 12 && x < 14 && y >= 6 && y <= 10);
        if (!top && !front && !side) return 0;
        float m = 0.95f + n * 0.1f;
        if (top) return g ? col3(255, 236, 120, m, 255) : col3(236, 236, 242, m, 255);
        if (front) return g ? col3(226, 184, 52, m, 255) : col3(186, 186, 196, m, 255);
        return g ? col3(176, 132, 30, m, 255) : col3(140, 140, 150, m, 255); }
    case T_POWDER: {
        float w = (y - 5) * 0.9f;
        if (y < 5 || y > 13 || fabsf(x - 7.5f) > w) return 0;
        if (n > 0.9f) return col3(50, 50, 52, 1.0f, 255);
        return col3(120, 120, 124, 0.7f + n * 0.7f, 255); }
    case T_APPLE: {
        float dx = x - 8.0f, dy = y - 9.5f, d = dx * dx + dy * dy;
        if (y >= 3 && y <= 4 && x == 8) return col3(100, 70, 35, 1.0f, 255);
        if (y == 3 && x >= 9 && x <= 11) return col3(70, 170, 50, 1.0f, 255);
        if (d > 27.0f) return 0;
        if (d > 20.0f) return col3(130, 20, 20, 1.0f, 255);
        if (x == 6 && y == 7) return RGBA(255, 190, 190, 255);
        return col3(205, 35, 35, 0.9f + n * 0.15f - dx * 0.03f, 255); }
    case T_FSTEEL: {
        float dx = x - 5.5f, dy = y - 10.5f, d = sqrtf(dx * dx + dy * dy);
        if (d >= 2.6f && d <= 4.3f) return col3(190, 192, 202, 0.9f + n * 0.2f, 255);
        float fx = x - 11.0f, fy = y - 5.0f;
        if (fabsf(fx) * 0.9f + fabsf(fy) * 0.8f <= 3.2f) return col3(100, 104, 116, 0.85f + n * 0.3f + (fx + fy < -1 ? 0.3f : 0.0f), 255);
        if (x >= 7 && x <= 9 && y >= 8 && y <= 9) return col3(190, 192, 202, 0.95f, 255);
        return 0; }
    case T_STICK: return tool_px(4, 0, x, y);
    case T_TALLGRASS:
        for (int k = 0; k < 7; k++) {
            int hgt = 6 + (int)(tz(t, k, 31) * 9);
            float bx = 1.5f + k * 2.15f, lean = (tz(t, k, 32) - 0.5f) * 5.0f;
            int up = 15 - y;
            if (up < hgt) {
                float cx = bx + lean * up * up / (float)(hgt * hgt);
                if (fabsf(x - cx) < (up < hgt / 2 ? 0.95f : 0.55f)) return col3(84, 150, 46, 0.7f + up * 0.03f + n * 0.2f, 255);
            }
        }
        return 0;
    case T_ROSE: case T_DANDY: {
        int rose = t == T_ROSE;
        float dx = x - 7.5f, dy = y - (rose ? 4.5f : 6.5f), d = dx * dx + dy * dy;
        if (d <= (rose ? 12.0f : 8.0f)) {
            if (d < 2.0f) return rose ? col3(95, 10, 20, 1.0f, 255) : col3(215, 140, 20, 1.0f, 255);
            return rose ? col3(214, 36, 40, 0.8f + n * 0.35f, 255) : col3(248, 220, 40, 0.85f + n * 0.25f, 255);
        }
        if ((x == 7 || x == 8) && y >= 7) return col3(52, 122, 36, 0.8f + n * 0.3f, 255);
        if ((y == 11 && x >= 4 && x <= 6) || (y == 12 && x >= 5 && x <= 6) || (y == 10 && x >= 9 && x <= 11) || (y == 11 && x == 9))
            return col3(66, 145, 44, 0.85f + n * 0.25f, 255);
        return 0; }
    case T_CACT_S: {
        if (x == 0 || x == 15) return col3(24, 78, 30, 0.9f + n * 0.2f, 255);
        if ((x % 4) == 2 && ((y + x) % 5) == 0) return col3(225, 230, 180, 1.0f, 255);
        return col3(54, 134, 50, ((x % 4) == 0 ? 0.72f : 0.95f) + n * 0.15f, 255); }
    case T_CACT_T: {
        if (x == 0 || y == 0 || x == 15 || y == 15) return col3(24, 78, 30, 0.9f + n * 0.2f, 255);
        if (x == 3 || y == 3 || x == 12 || y == 12) return col3(130, 180, 90, 0.9f + n * 0.15f, 255);
        return col3(66, 148, 58, 0.85f + n * 0.2f, 255); }
    case T_SANDST_S: {
        float m = 0.9f + n * 0.12f;
        if (y == 3 || y == 12) return col3(176, 160, 104, m, 255);
        if (y < 3) return col3(228, 216, 156, m, 255);
        if (y > 12) return col3(196, 180, 120, m + bl * 0.1f, 255);
        return col3(214, 199, 138, m - (((x + y * 3) % 11) == 0 ? 0.14f : 0.0f), 255); }
    case T_SANDST_T:
        if (x == 0 || y == 0 || x == 15 || y == 15) return col3(194, 178, 120, 0.95f + n * 0.1f, 255);
        return col3(222, 209, 148, 0.9f + n * 0.12f, 255);
    case T_WOOL: {
        float curl = sinf((x + tz(t, x / 3, y / 3) * 4) * 1.4f) * sinf((y + tz(t + 5, x / 3, y / 3) * 4) * 1.4f);
        return col3(232, 231, 224, 0.91f + curl * 0.07f + n * 0.05f, 255); }
    case T_SHEARS: {
        /* iki capraz agiz + iki halka sap */
        float px = x + 0.5f, py = y + 0.5f;
        for (int k = 0; k < 2; k++) {
            float mx = k ? 16.0f - px : px;
            float along = (mx - 4.0f) * 0.60f + (11.0f - py) * 0.80f, side = (mx - 4.0f) * 0.80f - (11.0f - py) * 0.60f;
            if (along > -0.5f && along < 11.5f && fabsf(side) < 1.35f - along * 0.07f)
                return col3(k ? 168 : 210, k ? 170 : 212, k ? 182 : 224, 0.92f + n * 0.12f, 255);
            float r = sqrtf((mx - 3.8f) * (mx - 3.8f) + (py - 12.4f) * (py - 12.4f));
            if (r >= 1.3f && r <= 3.0f) return col3(150, 44, 40, 0.9f + n * 0.2f, 255);
        }
        return 0; }
    case T_BED_TF:
        if (x == 0 || x == 15) return col3(120, 24, 28, 0.95f + n * 0.1f, 255);
        if (y <= 1) return col3(226, 222, 210, 0.95f + n * 0.08f, 255);
        return col3(176, 36, 40, 0.88f + n * 0.12f + (((x + y) % 6) == 0 ? 0.1f : 0.0f), 255);
    case T_BED_TH:
        if (x == 0 || x == 15) return col3(120, 24, 28, 0.95f + n * 0.1f, 255);
        if (y >= 1 && y <= 7 && x >= 2 && x <= 13) return col3(244, 242, 236, (y == 7 || x == 13 ? 0.84f : 0.97f) + n * 0.05f, 255);
        if (y <= 10) return col3(214, 210, 198, 0.95f + n * 0.08f, 255);
        return col3(176, 36, 40, 0.88f + n * 0.12f, 255);
    case T_BED_SF: case T_BED_SH:
        if (y < 7) {
            if (t == T_BED_SH && y < 4) return col3(232, 228, 218, 0.9f + n * 0.1f, 255);
            return col3(158, 30, 34, 0.9f + n * 0.14f - y * 0.02f, 255);
        }
        if (y < 12) return col3(150, 112, 66, 0.85f + n * 0.2f - (y == 11 ? 0.2f : 0.0f), 255);
        if (x < 3 || x > 12) return col3(100, 72, 40, 0.9f + n * 0.2f, 255);
        return 0;
    case T_BED_ICON:
        if (y >= 4 && y <= 11 && x >= 0 && x <= 1) return col3(110, 80, 46, 1.0f, 255);
        if (y >= 5 && y <= 7 && x >= 2 && x <= 5) return col3(244, 242, 236, y == 7 ? 0.85f : 1.0f, 255);
        if (y >= 6 && y <= 9 && x >= 2) return col3(180, 36, 40, 0.9f + n * 0.15f + (y == 6 ? 0.15f : 0.0f), 255);
        if (y >= 10 && y <= 11 && x >= 2) return col3(150, 112, 66, 0.9f + n * 0.15f, 255);
        if (y >= 12 && y <= 13 && (x <= 1 || x >= 14)) return col3(100, 72, 40, 1.0f, 255);
        return 0;
    case T_SBRICK: {
        int row = y / 8, jx = row ? 3 : 11;
        if (y % 8 == 7 || x == jx) return col3(72, 72, 74, 0.9f + n * 0.2f, 255);
        float m = 0.9f + n * 0.14f + bl * 0.12f;
        if (y % 8 == 0 || x == (jx + 1) % 16) m += 0.18f;
        if (y % 8 == 6) m -= 0.14f;
        return col3(126, 126, 128, m, 255); }
    default:
        if (t >= T_TOOL && t < T_TOOL + 16) return tool_px((t - T_TOOL) / 4, (t - T_TOOL) % 4, x, y);
        if (t >= T_CRACK && t < T_CRACK + 10) {
            int st = t - T_CRACK;
            float a = fabsf(tvn(t, x + 0.5f, y + 0.5f) - 0.5f), b = fabsf(tvn(t + 20, x + 0.5f, y + 0.5f) - 0.5f);
            float th = 0.012f + st * 0.006f;
            if (a < th || b < th) return RGBA(25, 25, 25, 210);
        }
        return 0;
    }
}
/* atlas ve ikonlar PSP doku onbellegi icin "swizzle" edilir (cizim belirgin sekilde hizlanir) */
static void swizzle(u32 *out, const u32 *in, int w, int h) { /* Switch'te swizzle gerekmez: dogrusal kopya */
    memcpy(out, in, (size_t)w * h * 4);
}

/* ---------------- envanter ikonlari: izometrik blok ve esya resimleri ---------------- */
#define ICW 256
#define ICH 512
#define ICO 24 /* ikon boyutu; her ikon 32x32 hucrede durur */
static u32 __attribute__((aligned(16))) icons[ICW * ICH];
static u32 texwork[ICW * ICH];
static u32 atlas_lin[ATW * ATH];
_Static_assert(NB <= 128, "ikon atlasi 128 kimlik alir");
_Static_assert(NB == 125, "kayit dosyalari bu kimliklere bagli");

static u32 tile_at(int t, float u, float v) {
    int x = (int)(u * 16.0f), y = (int)(v * 16.0f);
    if (x < 0) x = 0;
    if (x > 15) x = 15;
    if (y < 0) y = 0;
    if (y > 15) y = 15;
    return atlas_lin[((t >> 3) * 16 + y) * ATW + (t & 7) * 16 + x];
}
static int flat_icon(u8 id) { return !is_block(id) || is_plant(id) || is_bed(id) || is_door(id) || id == FIRE; }
/* duz cizilen (kup olmayan) seylerin dokusu */
static int flat_tile(u8 id) { return is_bed(id) ? T_BED_ICON : (is_door(id) ? T_DOOR_ICON : (is_block(id) ? TILE[id][1] : item_tile(id))); }
static u32 shade_px(u32 c, float m) {
    return col3(c & 255, (c >> 8) & 255, (c >> 16) & 255, m, (c >> 24) & 255);
}
/* ikonun (x,y) noktasindaki rengi */
static u32 icon_sample(u8 id, float x, float y) {
    if (flat_icon(id)) {
        return tile_at(flat_tile(id), x / ICO, y / ICO);
    }
    /* ust yuz */
    float a = ((x - 12.0f) / 11.0f + (y - 0.5f) / 5.75f) * 0.5f;
    float b = ((y - 0.5f) / 5.75f - (x - 12.0f) / 11.0f) * 0.5f;
    if (a >= 0 && a < 1 && b >= 0 && b < 1) {
        u32 c = tile_at(TILE[id][0], a, b);
        return shade_px(c, 1.08f);
    }
    if (x >= 1 && x < 12) { /* sol yuz */
        float u = (x - 1.0f) / 11.0f, v = (y - 6.25f - 5.75f * u) / 11.5f;
        if (v >= 0 && v < 1) return shade_px(tile_at(is_chest(id) ? T_CHEST_F : TILE[id][1], u, v), 0.80f);
    }
    if (x >= 12 && x < 23) { /* sag yuz */
        float u = (x - 12.0f) / 11.0f, v = (y - 12.0f + 5.75f * u) / 11.5f;
        if (v >= 0 && v < 1) return shade_px(tile_at(TILE[id][1], u, v), 0.60f);
    }
    return 0;
}
static void gen_icons(void) {
    memset(texwork, 0, sizeof(texwork));
    for (int id = 1; id < NB; id++) {
        u32 *cell = texwork + (id / 8) * 32 * ICW + (id % 8) * 32;
        for (int py = 0; py < ICO; py++)
            for (int px = 0; px < ICO; px++) {
                int r = 0, g = 0, b = 0, a = 0;
                for (int sy = 0; sy < 3; sy++)
                    for (int sx = 0; sx < 3; sx++) {
                        u32 c = icon_sample(id, px + (sx + 0.5f) / 3.0f, py + (sy + 0.5f) / 3.0f);
                        int ca = c >> 24;
                        r += (c & 255) * ca; g += ((c >> 8) & 255) * ca; b += ((c >> 16) & 255) * ca; a += ca;
                    }
                if (!a) continue;
                int al = a / 9;
                if (id == GLASS && al < 110) al = 110; /* cam envanterde secilebilsin */
                cell[py * ICW + px] = RGBA(r / a, g / a, b / a, al);
            }
        if (flat_icon(id)) { /* esyalara koyu dis cizgi */
            static u8 edge[ICO * ICO];
            for (int py = 0; py < ICO; py++)
                for (int px = 0; px < ICO; px++) {
                    int near_ = 0;
                    if ((cell[py * ICW + px] >> 24) < 40) {
                        if (px > 0 && (cell[py * ICW + px - 1] >> 24) > 150) near_ = 1;
                        if (px < ICO - 1 && (cell[py * ICW + px + 1] >> 24) > 150) near_ = 1;
                        if (py > 0 && (cell[(py - 1) * ICW + px] >> 24) > 150) near_ = 1;
                        if (py < ICO - 1 && (cell[(py + 1) * ICW + px] >> 24) > 150) near_ = 1;
                    }
                    edge[py * ICO + px] = near_;
                }
            for (int py = 0; py < ICO; py++)
                for (int px = 0; px < ICO; px++)
                    if (edge[py * ICO + px]) cell[py * ICW + px] = RGBA(10, 10, 14, 190);
        }
    }
    swizzle(icons, texwork, ICW, ICH);
}

static void gen_tex(void) {
    for (int t = 0; t < T_END; t++)
        for (int y = 0; y < 16; y++)
            for (int x = 0; x < 16; x++)
                atlas_lin[((t >> 3) * 16 + y) * ATW + (t & 7) * 16 + x] = tile_px(t, x, y);
    swizzle(atlas, atlas_lin, ATW, ATH);
    gen_icons();
    sceKernelDcacheWritebackAll();
}
/* su karosu zamanla yeniden uretilir (yalnizca 256 piksel) */
static void anim_water(float t) {
    static float next;
    if (t < next) return;
    next = t + 0.11f;
    u8 *o = (u8 *)atlas;
    const float k = PI / 8.0f; /* 16 pikselde bir tam dalga: karolar kesintisiz birlesir */
    for (int y = 0; y < 16; y++)
        for (int x = 0; x < 16; x++) {
            float w = sinf(2 * y * k + sinf(x * k + t * 1.3f) * 1.7f + t * 1.8f) * 0.75f + sinf(2 * x * k - t * 1.1f + y * k) * 0.25f;
            float m = 0.90f + w * 0.08f + tz(T_WATER, x, y) * 0.04f + (w > 0.78f ? 0.16f : 0);
            u32 c = col3(46, 90, 215, m, 255);
            int bx = ((T_WATER & 7) * 16 + x) * 4, by = (T_WATER >> 3) * 16 + y;
            int idx = by * (ATW * 4) + bx;
            memcpy(o + idx, &c, 4);
        }
    sceKernelDcacheWritebackRange(atlas, sizeof(atlas));
}
static void bind_atlas(void) {
    sceGuTexMode(GU_PSM_8888, 0, 0, 1);
    sceGuTexImage(0, ATW, ATH, ATW, atlas);
}
static void bind_icons(void) {
    sceGuTexMode(GU_PSM_8888, 0, 0, 1);
    sceGuTexImage(0, ICW, ICH, ICW, icons);
}
static void setup_tex(void) {
    bind_atlas();
    sceGuTexFunc(GU_TFX_MODULATE, GU_TCC_RGBA);
    sceGuTexFilter(GU_NEAREST, GU_NEAREST);
    sceGuTexWrap(GU_CLAMP, GU_CLAMP);
    sceGuTexScale(1.0f, 1.0f);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuAlphaFunc(GU_GREATER, 0, 0xff);
    sceGuEnable(GU_ALPHA_TEST);
}

/* ---------------- bolum (16x16x16) mesh sistemi ---------------- */
#define NSY (WY / CS)
#define NSEC (NCX * NSY * NCZ)
#define SIDX(sx,sy,sz) (((sy) * NCZ + (sz)) * NCX + (sx))
/* 12 baytlik sikistirilmis kose: eski 24 baytlik bicimin yarisi */
typedef struct { unsigned short u, v, c; short x, y, z; } VC;
#define VTC (GU_TEXTURE_16BIT|GU_COLOR_5650|GU_VERTEX_16BIT|GU_TRANSFORM_3D)
#define VTW (GU_TEXTURE_16BIT|GU_COLOR_4444|GU_VERTEX_16BIT|GU_TRANSFORM_3D)
typedef struct {
    void *mem;
    VC *op, *tr;
    unsigned short *opi, *tri;
    int grp[9];          /* opak indeks baslangiclari: 0..5 yuz yonu, 6 ozel bloklar, 7 bitkiler, 8 toplam */
    int ntr, bytes;
    GXMesh gop, gtr;     /* GL tamponlari (opak / seffaf) */
    u8 conn[6];          /* bir yuzden girince hangi yuzlerden gorulebilir */
    u8 built, dirty, urgent, conn_dirty;
    float seen;
} Sec;
static Sec sec[NSEC];
static int mesh_bytes, full_build = 1;

static void free_sec(Sec *s) {
    gx_mesh_free(&s->gop); gx_mesh_free(&s->gtr);
    if (s->mem) { free(s->mem); mesh_bytes -= s->bytes; }
    s->mem = NULL; s->op = s->tr = NULL; s->opi = s->tri = NULL;
    memset(s->grp, 0, sizeof(s->grp));
    s->ntr = s->bytes = 0; s->built = 0; s->dirty = 1;
}
/* dunya degisince: her sey silinir, gorunenler ihtiyac oldukca uretilir */
static void rebuild_all(void) {
    for (int i = 0; i < NSEC; i++) { free_sec(&sec[i]); sec[i].conn_dirty = 1; sec[i].urgent = 0; sec[i].seen = 0; }
    full_build = 1;
}

static void update_top(int x, int z) {
    for (int y = WY - 1; y >= 0; y--)
        if (blocks_light(world[IDX(x, y, z)])) { topy[x + WX * z] = y; return; }
    topy[x + WX * z] = -1;
}
static int lit(int x, int y, int z) {
    if (y >= WY || x < 0 || z < 0 || x >= WX || z >= WZ) return 1;
    return y > topy[x + WX * z];
}
static void mark_box(int x0, int y0, int z0, int x1, int y1, int z1, int urgent) {
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (z0 < 0) z0 = 0;
    if (x1 > WX - 1) x1 = WX - 1;
    if (y1 > WY - 1) y1 = WY - 1;
    if (z1 > WZ - 1) z1 = WZ - 1;
    for (int sy = y0 / CS; sy <= y1 / CS; sy++)
        for (int sz = z0 / CS; sz <= z1 / CS; sz++)
            for (int sx = x0 / CS; sx <= x1 / CS; sx++) {
                Sec *s = &sec[SIDX(sx, sy, sz)];
                s->dirty = 1;
                if (urgent) s->urgent = 1;
            }
}
static int sb_bg; /* 1: arka plan degisikligi (su, ekin); mesh butce icinde yenilenir */
static void block_changed(int x, int y, int z, u8 was, u8 now);
static void sb(int x, int y, int z, u8 b) {
    if (!inb(x, y, z) || world[IDX(x, y, z)] == b) return;
    int old = topy[x + WX * z];
    u8 was = world[IDX(x, y, z)];
    world[IDX(x, y, z)] = b;
    update_top(x, z);
    int now = topy[x + WX * z];
    mark_box(x - 1, y - 1, z - 1, x + 1, y + 1, z + 1, !sb_bg);
    sec[SIDX(x / CS, y / CS, z / CS)].conn_dirty = 1;
    if (now != old) /* golge degisti: alttaki bolumler de yenilenir */
        mark_box(x - 1, (now < old ? now : old) - 1, z - 1, x + 1, (now > old ? now : old) + 1, z + 1, 0);
    block_changed(x, y, z, was, b);
}

static const int FN[6][3] = {{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}};
static const int FC[6][4][3] = {
    {{1,0,0},{1,1,0},{1,1,1},{1,0,1}},
    {{0,0,1},{0,1,1},{0,1,0},{0,0,0}},
    {{0,1,0},{0,1,1},{1,1,1},{1,1,0}},
    {{0,0,1},{0,0,0},{1,0,0},{1,0,1}},
    {{0,0,1},{1,0,1},{1,1,1},{0,1,1}},
    {{1,0,0},{0,0,0},{0,1,0},{1,1,0}}
};
static const float FSH[6] = {0.78f, 0.78f, 1.0f, 0.5f, 0.88f, 0.88f};

static int see_through(u8 n) { return n == AIR || n == FIRE || is_custom(n) || is_hidden(n) || n == ZPORTAL; }
static int vis(u8 b, u8 n) {
    if (b == ZPORTAL) return n == AIR || n == FIRE || is_water(n) || is_custom(n);
    if (is_water(b)) return see_through(n);
    if (b == FIRE) return n == AIR || is_water(n) || n == GLASS || n == LEAVES || is_custom(n);
    if (b == GLASS) return see_through(n) || is_water(n) || n == LEAVES;
    if (b == LEAVES) return see_through(n) || is_water(n) || n == GLASS;
    return see_through(n) || is_water(n) || n == GLASS || n == LEAVES;
}
/* su yuzeyi yuksekligi (256 = tam blok) */
static int water_h(u8 b) { return (b == WATER || b == WFALL) ? 224 : (b - WFLOW + 1) * 28; }
/* (x,z) kosesini paylasan dort hucrenin ortalamasi: akan su egimli ve kesintisiz gorunur */
static int water_corner(int x, int y, int z) {
    int sum = 0, w = 0;
    for (int dz = -1; dz <= 0; dz++)
        for (int dx = -1; dx <= 0; dx++) {
            if (is_water(gb(x + dx, y + 1, z + dz))) return 256;
            u8 b = gb(x + dx, y, z + dz);
            if (is_water(b)) { int k = (b == WATER || b == WFALL) ? 5 : 1; sum += water_h(b) * k; w += k; }
            else if (!solid_b(b)) w++;
        }
    return w ? sum / w : 224;
}
static u32 mk(const u8 *c, float s, int a) {
    int r = (int)(c[0] * s), g = (int)(c[1] * s), b = (int)(c[2] * s);
    if (r > 255) r = 255;
    if (g > 255) g = 255;
    if (b > 255) b = 255;
    return RGBA(r, g, b, a);
}

/* kose basina ortam golgelemesi (ambient occlusion) */
static float ao_at(int x, int y, int z, int f, int k) {
    const int *n = FN[f], *p = FC[f][k];
    int ax = n[0] ? 0 : (n[1] ? 1 : 2), b1 = (ax + 1) % 3, b2 = (ax + 2) % 3;
    int d1[3] = {0, 0, 0}, d2[3] = {0, 0, 0};
    d1[b1] = p[b1] ? 1 : -1; d2[b2] = p[b2] ? 1 : -1;
    int bx = x + n[0], by = y + n[1], bz = z + n[2];
    int s1 = blocks_light(gb(bx + d1[0], by + d1[1], bz + d1[2]));
    int s2 = blocks_light(gb(bx + d2[0], by + d2[1], bz + d2[2]));
    int c = blocks_light(gb(bx + d1[0] + d2[0], by + d1[1] + d2[1], bz + d1[2] + d2[2]));
    int lvl = (s1 && s2) ? 0 : 3 - (s1 + s2 + c);
    static const float AOV[4] = {0.55f, 0.72f, 0.86f, 1.0f};
    return AOV[lvl];
}

/* gecici mesh tamponlari */
#define MAXQ_OP 16000
#define MAXQ_TR 6000
static VC tmp_op[MAXQ_OP * 4], tmp_tr[MAXQ_TR * 4];
static unsigned short tmp_opi[MAXQ_OP * 6], tmp_tri[MAXQ_TR * 6];
typedef struct { VC *v; unsigned short *ix; int nv, ni, maxv, maxi; } MB;

/* karanlik dunyada her sey mor-siyah bir tona boyanir */
#define DIM_R (cur_dim == 2 ? 0.66f : (cur_dim == 3 ? 0.68f : 0.34f))
#define DIM_G (cur_dim == 2 ? 0.24f : (cur_dim == 3 ? 0.60f : 0.25f))
#define DIM_B (cur_dim == 2 ? 0.20f : (cur_dim == 3 ? 0.84f : 0.50f))
static unsigned short lum565(float s) {
    int l = (int)(s * 255.0f);
    if (l > 255) l = 255;
    int r = l, g = l, b = l;
    if (cur_dim) { r = (int)(l * DIM_R); g = (int)(l * DIM_G); b = (int)(l * DIM_B); }
    return (unsigned short)((r >> 3) | ((g >> 2) << 5) | ((b >> 3) << 11));
}
static unsigned short lum4444(float s, int a) {
    int l = (int)(s * 255.0f);
    if (l > 255) l = 255;
    int r = l, g = l, b = l;
    if (cur_dim) { r = (int)(l * DIM_R); g = (int)(l * DIM_G); b = (int)(l * DIM_B); }
    return (unsigned short)((r >> 4) | ((g >> 4) << 4) | ((b >> 4) << 8) | ((a >> 4) << 12));
}

static void emit_face(MB *m, int x, int y, int z, int f, u8 b, int trans) {
    if (m->nv + 4 > m->maxv || m->ni + 6 > m->maxi) return;
    int nx = x + FN[f][0], ny = y + FN[f][1], nz = z + FN[f][2];
    float var = 0.92f + (hsh(x, y, z) & 7) * 0.012f;
    float lt = lit(nx, ny, nz) ? 1.0f : 0.5f;
    if (b == GLOW || b == FIRE || b == MAGMA || b == CRYOBS || b == ZPORTAL) lt = cur_dim ? 2.2f : 1.2f;
    float sh = FSH[f] * lt * var;
    int water = is_water(b);
    int tile = TILE[b][f == 2 ? 0 : (f == 3 ? 2 : 1)];
    float ao[4];
    for (int k = 0; k < 4; k++) ao[k] = (trans || b == GLOW || b == MAGMA) ? 1.0f : ao_at(x, y, z, f, k);
    /* PSP'de on yuz saat yonundedir; indeksler buna gore dizilir */
    static const int T0[6] = {0, 2, 1, 0, 3, 2}, T1[6] = {1, 3, 2, 1, 0, 3};
    const int *T = (ao[1] + ao[3] > ao[0] + ao[2]) ? T1 : T0;
    int base = m->nv;
    for (int k = 0; k < 4; k++) {
        float u, v;
        face_uvp(f, FC[f][k], tile, &u, &v);
        VC *p = &m->v[m->nv++];
        p->u = (unsigned short)(u * 32768.0f + 0.5f);
        p->v = (unsigned short)(v * 32768.0f + 0.5f);
        p->c = trans ? lum4444(sh * ao[k], water ? 170 : (b == ZPORTAL ? 150 : 255)) : lum565(sh * ao[k]);
        int top = FC[f][k][1] ? (water ? water_corner(x + FC[f][k][0], y, z + FC[f][k][2]) : 256) : 0;
        p->x = ((x & (CS - 1)) + FC[f][k][0]) * 256;
        p->y = (y & (CS - 1)) * 256 + top;
        p->z = ((z & (CS - 1)) + FC[f][k][2]) * 256;
    }
    for (int t = 0; t < 6; t++) m->ix[m->ni++] = base + T[t];
}

/* cim ve cicekler: carpraz iki duzlem */
static void emit_plant(MB *m, int x, int y, int z, u8 b) {
    static const short P[2][4][2] = {
        {{36, 36}, {36, 36}, {220, 220}, {220, 220}},
        {{36, 220}, {36, 220}, {220, 36}, {220, 36}}
    };
    static const int VY[4] = {0, 1, 1, 0}, VU[4] = {0, 0, 1, 1};
    static const int T[12] = {0, 1, 2, 0, 2, 3, 0, 2, 1, 0, 3, 2};
    float sh = (lit(x, y, z) ? 0.96f : 0.55f) * (0.92f + (hsh(x, y, z) & 7) * 0.012f);
    int ox = (int)(hsh(x, 3, z) % 49) - 24, oz = (int)(hsh(x, 5, z) % 49) - 24;
    for (int q = 0; q < 2; q++) {
        if (m->nv + 4 > m->maxv || m->ni + 12 > m->maxi) return;
        int base = m->nv;
        for (int k = 0; k < 4; k++) {
            float u, v;
            tile_uv(TILE[b][1], (float)VU[k], (float)(1 - VY[k]), &u, &v);
            VC *p = &m->v[m->nv++];
            p->u = (unsigned short)(u * 32768.0f + 0.5f);
            p->v = (unsigned short)(v * 32768.0f + 0.5f);
            p->c = lum565(sh);
            p->x = (x & (CS - 1)) * 256 + P[q][k][0] + ox;
            p->y = (y & (CS - 1)) * 256 + VY[k] * 240;
            p->z = (z & (CS - 1)) * 256 + P[q][k][1] + oz;
        }
        for (int t = 0; t < 12; t++) m->ix[m->ni++] = base + T[t];
    }
}

/* ekinler: dikey dort duzlem ('#' bicimi) */
static void emit_crop(MB *m, int x, int y, int z, u8 b) {
    static const short P[4][2][2] = {
        {{16, 72}, {240, 72}}, {{240, 184}, {16, 184}}, {{72, 240}, {72, 16}}, {{184, 16}, {184, 240}}
    };
    static const int VY[4] = {0, 1, 1, 0}, VU[4] = {0, 0, 1, 1};
    static const int T[12] = {0, 1, 2, 0, 2, 3, 0, 2, 1, 0, 3, 2};
    float sh = (lit(x, y, z) ? 0.98f : 0.6f) * (0.92f + (hsh(x, y, z) & 7) * 0.012f);
    for (int q = 0; q < 4; q++) {
        if (m->nv + 4 > m->maxv || m->ni + 12 > m->maxi) return;
        int base = m->nv;
        for (int k = 0; k < 4; k++) {
            float u, v;
            tile_uv(TILE[b][1], (float)VU[k], (float)(1 - VY[k]), &u, &v);
            VC *p = &m->v[m->nv++];
            p->u = (unsigned short)(u * 32768.0f + 0.5f);
            p->v = (unsigned short)(v * 32768.0f + 0.5f);
            p->c = lum565(sh);
            p->x = (x & (CS - 1)) * 256 + P[q][VU[k]][0];
            p->y = (y & (CS - 1)) * 256 + VY[k] * 256;
            p->z = (z & (CS - 1)) * 256 + P[q][VU[k]][1];
        }
        for (int t = 0; t < 12; t++) m->ix[m->ni++] = base + T[t];
    }
}

/* hucre icinde kutu bicimli bloklar: sandik, kapi, sunak tasi */
static void emit_cbox(MB *m, int x, int y, int z, u8 b) {
    static const int T[6] = {0, 2, 1, 0, 3, 2};
    static const int CHF[4] = {1, 0, 5, 4}; /* sandigin on yuzu oyuncuya bakar */
    float q[6];
    block_box(b, q);
    int front = is_chest(b) ? CHF[b - CHEST] : -1;
    for (int f = 0; f < 6; f++) {
        int ax = f / 2;
        float edge = (f & 1) ? q[ax] : q[ax + 3];
        if (((f & 1) ? edge <= 0.0f : edge >= 1.0f) && opaque_b(gb(x + FN[f][0], y + FN[f][1], z + FN[f][2]))) continue;
        if (m->nv + 4 > m->maxv || m->ni + 6 > m->maxi) return;
        float sh = FSH[f] * (lit(x, y, z) ? 1.0f : 0.55f);
        int tile = f == front ? T_CHEST_F : TILE[b][f == 2 ? 0 : (f == 3 ? 2 : 1)];
        int base = m->nv;
        for (int k = 0; k < 4; k++) {
            float p3[3], t3[3], u, v;
            for (int i = 0; i < 3; i++) {
                p3[i] = FC[f][k][i] ? q[i + 3] : q[i];
                t3[i] = is_door(b) ? p3[i] : (float)FC[f][k][i]; /* kapi kirpilir, digerleri tum karoyu alir */
            }
            switch (f) {
            case 0: u = 1 - t3[2]; v = 1 - t3[1]; break;
            case 1: u = t3[2];     v = 1 - t3[1]; break;
            case 2: case 3: u = t3[0]; v = t3[2]; break;
            case 4: u = t3[0];     v = 1 - t3[1]; break;
            default: u = 1 - t3[0]; v = 1 - t3[1]; break;
            }
            tile_uv(tile, u, v, &u, &v);
            VC *p = &m->v[m->nv++];
            p->u = (unsigned short)(u * 32768.0f + 0.5f);
            p->v = (unsigned short)(v * 32768.0f + 0.5f);
            p->c = lum565(sh);
            p->x = (x & (CS - 1)) * 256 + (int)(p3[0] * 256);
            p->y = (y & (CS - 1)) * 256 + (int)(p3[1] * 256);
            p->z = (z & (CS - 1)) * 256 + (int)(p3[2] * 256);
        }
        for (int t = 0; t < 6; t++) m->ix[m->ni++] = base + T[t];
    }
}

/* yatak: yarim yukseklikte kutu; ust doku yastik bas ucuna gelecek sekilde dondurulur */
static void emit_bed(MB *m, int x, int y, int z, u8 b) {
    static const int T[6] = {0, 2, 1, 0, 3, 2};
    int dir = (b - BED) & 3, head = (b - BED) >= 4;
    int px_ = x + (head ? -BDX[dir] : BDX[dir]), pz_ = z + (head ? -BDZ[dir] : BDZ[dir]);
    for (int f = 0; f < 6; f++) {
        int nx = x + FN[f][0], ny = y + FN[f][1], nz = z + FN[f][2];
        if (f != 2) {
            if (nx == px_ && ny == y && nz == pz_ && is_bed(gb(nx, ny, nz))) continue; /* iki yarinin arasi */
            u8 nb = gb(nx, ny, nz);
            if (!is_bed(nb) && !vis(GRASS, nb)) continue;
        }
        if (m->nv + 4 > m->maxv || m->ni + 6 > m->maxi) return;
        float sh = FSH[f] * (lit(x, y, z) ? 1.0f : 0.55f);
        int base = m->nv;
        for (int k = 0; k < 4; k++) {
            const int *c = FC[f][k];
            float u, v;
            if (f == 2) {
                float cx = c[0] - 0.5f, cz = c[2] - 0.5f;
                float along = cx * BDX[dir] + cz * BDZ[dir] + 0.5f;
                float side = cx * -BDZ[dir] + cz * BDX[dir] + 0.5f;
                tile_uv(TILE[b][0], side, 1.0f - along, &u, &v);
            } else face_uvp(f, c, TILE[b][f == 3 ? 2 : 1], &u, &v);
            VC *p = &m->v[m->nv++];
            p->u = (unsigned short)(u * 32768.0f + 0.5f);
            p->v = (unsigned short)(v * 32768.0f + 0.5f);
            p->c = lum565(sh);
            p->x = ((x & (CS - 1)) + c[0]) * 256;
            p->y = (y & (CS - 1)) * 256 + c[1] * 144;
            p->z = ((z & (CS - 1)) + c[2]) * 256;
        }
        for (int t = 0; t < 6; t++) m->ix[m->ni++] = base + T[t];
    }
}

#define ALIGN16(n) (((n) + 15) & ~15)
/* 1 = basarili, 0 = bellek yok (eski mesh korunur) */
static int build_sec(int si) {
    static u8 mask[CS * CS * CS];
    Sec *s = &sec[si];
    int x0 = (si % NCX) * CS, z0 = ((si / NCX) % NCZ) * CS, y0 = (si / (NCX * NCZ)) * CS;
    MB op = { tmp_op, tmp_opi, 0, 0, MAXQ_OP * 4, MAXQ_OP * 6 };
    MB tr = { tmp_tr, tmp_tri, 0, 0, MAXQ_TR * 4, MAXQ_TR * 6 };
    int grp[9], plants = 0, custom = 0, i = 0;
    for (int y = y0; y < y0 + CS; y++)
        for (int z = z0; z < z0 + CS; z++)
            for (int x = x0; x < x0 + CS; x++, i++) {
                u8 b = world[IDX(x, y, z)];
                mask[i] = 0;
                if (!b || is_hidden(b)) continue;
                if (is_plant(b)) { plants = 1; continue; }
                if (is_custom(b)) { custom = 1; continue; }
                int trans = (is_water(b) || b == GLASS || b == FIRE || b == ZPORTAL);
                for (int f = 0; f < 6; f++) {
                    u8 nb = gb(x + FN[f][0], y + FN[f][1], z + FN[f][2]);
                    /* suyun yuzeyi blogun altinda kaldigi icin ustu kapali olsa da cizilir */
                    if (!vis(b, nb) && !(f == 2 && is_water(b) && !is_water(nb))) continue;
                    if (trans) emit_face(&tr, x, y, z, f, b, 1);
                    else mask[i] |= 1 << f;
                }
            }
    for (int f = 0; f < 6; f++) { /* opak yuzler yon yon gruplanir */
        grp[f] = op.ni; i = 0;
        for (int y = y0; y < y0 + CS; y++)
            for (int z = z0; z < z0 + CS; z++)
                for (int x = x0; x < x0 + CS; x++, i++)
                    if (mask[i] & (1 << f)) emit_face(&op, x, y, z, f, world[IDX(x, y, z)], 0);
    }
    grp[6] = op.ni;
    if (custom)
        for (int y = y0; y < y0 + CS; y++)
            for (int z = z0; z < z0 + CS; z++)
                for (int x = x0; x < x0 + CS; x++) {
                    u8 b = world[IDX(x, y, z)];
                    if (is_bed(b)) emit_bed(&op, x, y, z, b);
                    else if (is_custom(b) && !is_plant(b)) emit_cbox(&op, x, y, z, b);
                }
    grp[7] = op.ni;
    if (plants)
        for (int y = y0; y < y0 + CS; y++)
            for (int z = z0; z < z0 + CS; z++)
                for (int x = x0; x < x0 + CS; x++) {
                    u8 b = world[IDX(x, y, z)];
                    if (is_crop(b)) emit_crop(&op, x, y, z, b);
                    else if (is_plant(b)) emit_plant(&op, x, y, z, b);
                }
    grp[8] = op.ni;

    int a = ALIGN16(op.nv * (int)sizeof(VC)), b = ALIGN16(op.ni * 2);
    int c = ALIGN16(tr.nv * (int)sizeof(VC)), d = ALIGN16(tr.ni * 2);
    int total = a + b + c + d;
    u8 *mem = NULL;
    if (total) {
        mem = (u8 *)memalign(16, total);
        if (!mem) return 0;
        memcpy(mem, op.v, op.nv * sizeof(VC));
        memcpy(mem + a, op.ix, op.ni * 2);
        memcpy(mem + a + b, tr.v, tr.nv * sizeof(VC));
        memcpy(mem + a + b + c, tr.ix, tr.ni * 2);
        sceKernelDcacheWritebackRange(mem, total);
    }
    free_sec(s);
    s->mem = mem; s->bytes = total; mesh_bytes += total;
    if (mem) {
        s->op = (VC *)mem; s->opi = (unsigned short *)(mem + a);
        s->tr = (VC *)(mem + a + b); s->tri = (unsigned short *)(mem + a + b + c);
    }
    memcpy(s->grp, grp, sizeof(grp)); s->ntr = tr.ni;
    gx_mesh_make(&s->gop, op.v, op.nv, VTC, op.ix, op.ni);
    gx_mesh_make(&s->gtr, tr.v, tr.nv, VTW, tr.ix, tr.ni);
    s->built = 1; s->dirty = 0; s->urgent = 0;
    return 1;
}

/* bolum icindeki acik bosluklari tarayip yuzler arasi gorus baglantisini bulur */
static void calc_conn(int si) {
    static u8 done[CS * CS * CS];
    static unsigned short stk[CS * CS * CS];
    Sec *s = &sec[si];
    int x0 = (si % NCX) * CS, z0 = ((si / NCX) % NCZ) * CS, y0 = (si / (NCX * NCZ)) * CS;
    int i = 0;
    for (int y = 0; y < CS; y++)
        for (int z = 0; z < CS; z++)
            for (int x = 0; x < CS; x++, i++)
                done[i] = opaque_b(world[IDX(x0 + x, y0 + y, z0 + z)]);
    memset(s->conn, 0, sizeof(s->conn));
    for (int start = 0; start < CS * CS * CS; start++) {
        if (done[start]) continue;
        int sp = 0, faces = 0;
        stk[sp++] = start; done[start] = 1;
        while (sp) {
            int c = stk[--sp], x = c & 15, z = (c >> 4) & 15, y = c >> 8;
            if (x == 15) faces |= 1; else if (!done[c + 1]) { done[c + 1] = 1; stk[sp++] = c + 1; }
            if (x == 0) faces |= 2;  else if (!done[c - 1]) { done[c - 1] = 1; stk[sp++] = c - 1; }
            if (y == 15) faces |= 4; else if (!done[c + 256]) { done[c + 256] = 1; stk[sp++] = c + 256; }
            if (y == 0) faces |= 8;  else if (!done[c - 256]) { done[c - 256] = 1; stk[sp++] = c - 256; }
            if (z == 15) faces |= 16; else if (!done[c + 16]) { done[c + 16] = 1; stk[sp++] = c + 16; }
            if (z == 0) faces |= 32;  else if (!done[c - 16]) { done[c - 16] = 1; stk[sp++] = c - 16; }
        }
        for (int f = 0; f < 6; f++) if (faces & (1 << f)) s->conn[f] |= faces;
    }
    s->conn_dirty = 0;
}

/* ---------------- dunya uretimi ---------------- */
/* ---- yerlesim plani ----
 * Kara / su dagilimi dogal bir gurultu alanindan cikar: dunya kenarindaki denizler gurultuyle
 * burusur (koylar, yarimadalar, girintiler); icerde duzensiz sekilli goller ve yer yer kivrilan
 * nehirler olusur. Dairesel sekil yoktur. Ana karaya bagli olmayan kara parcalari (kopuk adalar)
 * suya cevrilir, cok kucuk gol cukurlari doldurulur.
 * Kiyi: egimli kumsal (genisligi kiyi boyunca degisir), cakil seritleri, yer yer dogrudan cimli
 * kiyi; sualtinda kiyidan acildikca yavasca derinlesen sig raf.
 * Kuzey kenar dag duvari (RIM_W); guneydogu kosede duzensiz bir col. */
#define LAY_SIDE 21.0f   /* yan denizlerin ortalama kiyi cizgisi (kenara uzaklik) */
#define LAY_SOUTH 18.0f  /* guney denizin ortalama kiyi cizgisi */
static u8 lay_water[WX * WZ], lay_zone[WX * WZ], lay_dw[WX * WZ], lay_dl[WX * WZ]; /* zone: 0 normal, 1 col */
static u8 lay_mark[WX * WZ];
static int lay_q[WX * WZ], lay_touch;
/* mesafe alani: 3-4 "chamfer" (gercek uzakliga yakin, kare degil yuvarlak konturlar); birim = 1/3 blok */
static void dist_field(u8 *d, int target) {
    for (int i = 0; i < WX * WZ; i++) d[i] = lay_water[i] == target ? 0 : 255;
    for (int z = 0; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            int i = x + WX * z, v = d[i];
            if (x > 0 && d[i - 1] + 3 < v) v = d[i - 1] + 3;
            if (z > 0) {
                if (d[i - WX] + 3 < v) v = d[i - WX] + 3;
                if (x > 0 && d[i - WX - 1] + 4 < v) v = d[i - WX - 1] + 4;
                if (x < WX - 1 && d[i - WX + 1] + 4 < v) v = d[i - WX + 1] + 4;
            }
            d[i] = v > 255 ? 255 : v;
        }
    for (int z = WZ - 1; z >= 0; z--)
        for (int x = WX - 1; x >= 0; x--) {
            int i = x + WX * z, v = d[i];
            if (x < WX - 1 && d[i + 1] + 3 < v) v = d[i + 1] + 3;
            if (z < WZ - 1) {
                if (d[i + WX] + 3 < v) v = d[i + WX] + 3;
                if (x < WX - 1 && d[i + WX + 1] + 4 < v) v = d[i + WX + 1] + 4;
                if (x > 0 && d[i + WX - 1] + 4 < v) v = d[i + WX - 1] + 4;
            }
            d[i] = v > 255 ? 255 : v;
        }
}
#define DFLT(d) ((d) * (1.0f / 3.0f))
/* 4 komsulu tasma: ayni lay_water degerli bitisik hucreleri lay_mark yapar ve sayisini verir.
 * Hucreler lay_q[0..n-1] icinde kalir; lay_touch: harita kenarina (kuzey haric) deydi mi */
static int lay_fill(int start) {
    u8 v = lay_water[start];
    int hd = 0, tl = 0;
    lay_q[tl++] = start; lay_mark[start] = 1; lay_touch = 0;
    while (hd < tl) {
        int i = lay_q[hd++], x = i % WX, z = i / WX;
        if (x == 0 || x == WX - 1 || z == WZ - 1) lay_touch = 1;
        if (x > 0 && !lay_mark[i - 1] && lay_water[i - 1] == v) { lay_mark[i - 1] = 1; lay_q[tl++] = i - 1; }
        if (x < WX - 1 && !lay_mark[i + 1] && lay_water[i + 1] == v) { lay_mark[i + 1] = 1; lay_q[tl++] = i + 1; }
        if (z > 0 && !lay_mark[i - WX] && lay_water[i - WX] == v) { lay_mark[i - WX] = 1; lay_q[tl++] = i - WX; }
        if (z < WZ - 1 && !lay_mark[i + WX] && lay_water[i + WX] == v) { lay_mark[i + WX] = 1; lay_q[tl++] = i + WX; }
    }
    return tl;
}
/* alan buruklugu: koordinatlar genis olcekli gurultuyle oynatilir; sekiller dairesel / duz cikmaz */
static void lay_warp(int x, int z, float *wx, float *wz) {
    *wx = x + (fbm2(x * 0.035f + 11, z * 0.035f + 53) - 0.5f) * 44.0f;
    *wz = z + (fbm2(x * 0.035f + 97, z * 0.035f + 7) - 0.5f) * 44.0f;
}
/* kara / su maskesini uretir. Dondurdugu deger: ana karadan kopuk oldugu icin suya cevrilen kara orani (binde);
 * dunyanin ortasi kuzey dag seridine bagli degilse 1000 */
static int lay_build(int rivers, int lakes) {
    static u8 tmp[WX * WZ];
    for (int z = 0; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            int i = x + WX * z, water = 0;
            lay_zone[i] = 0;
            if (z < RIM_W) { lay_water[i] = 0; continue; } /* kuzey dag seridi her zaman kara */
            float wx, wz;
            lay_warp(x, z, &wx, &wz);
            int e = x < WX - 1 - x ? x : WX - 1 - x;
            float nt = clampf(1.0f - (z - RIM_W) / 36.0f, 0, 1); nt = nt * nt * (3 - 2 * nt); /* kuzey koselerde deniz uzaklasir */
            float a = e - LAY_SIDE + nt * 36.0f, b = (WZ - 1 - z) - LAY_SOUTH;
            float k = 14.0f, hh = fmaxf(k - fabsf(a - b), 0) / k; /* yumusak min: koseler yuvarlanir */
            float ed = fminf(a, b) - hh * hh * k * 0.25f;
            float fld = ed / 13.0f + (fbm2(wx * 0.028f + 31, wz * 0.028f + 77) - 0.5f) * 4.4f + (vn2(x * 0.085f + 5, z * 0.085f + 9) - 0.5f) * 0.8f;
            water = fld < 0 || e < 5 || WZ - 1 - z < 5; /* harita kenarinda her zaman bir miktar deniz */
            if (!water) {
                float cx = x - WX * 0.5f, cz = z - WZ * 0.5f;
                float nc = clampf((32.0f - sqrtf(cx * cx + cz * cz)) / 32.0f, 0, 1); /* dogma noktasi cevresi kuru kalir */
                float lk = fbm2(wx * 0.024f + 200, wz * 0.024f + 400) - nt * 0.25f - nc * 0.4f;
                if (lakes && lk > 0.645f) water = 1; /* duzensiz goller */
                if (rivers && nc < 0.4f && nt < 0.3f) { /* yer yer kopan, kivrilan akarsular */
                    float rv = fabsf(fbm2(wx * 0.017f + 500, wz * 0.017f + 500) - 0.5f);
                    float gt = fbm2(x * 0.02f + 700, z * 0.02f + 700);
                    if (gt > 0.5f && rv < 0.008f + (gt - 0.5f) * 0.12f) water = 1;
                }
            }
            lay_water[i] = water;
        }
    /* 3x3 cogunluk suzgeci: tek hucrelik cikinti / girintiler silinir, kiyi yumusar */
    for (int pass = 0; pass < 2; pass++) {
        memcpy(tmp, lay_water, sizeof(tmp));
        for (int z = RIM_W; z < WZ; z++)
            for (int x = 0; x < WX; x++) {
                int n = 0;
                for (int dz = -1; dz <= 1; dz++)
                    for (int dx = -1; dx <= 1; dx++) {
                        int xx = x + dx, zz = z + dz;
                        n += (xx < 0 || xx >= WX || zz >= WZ) ? 1 : tmp[xx + WX * zz];
                    }
                lay_water[x + WX * z] = n >= 5;
            }
    }
    /* ana kara: kuzey dag seridinden (her zaman kara) tasan parca; digerleri (kopuk adalar) suya doner.
     * Dunyanin ortasindaki kara bu parcaya bagli olmali, degilse maske kullanilamaz */
    memset(lay_mark, 0, sizeof(lay_mark));
    int center = -1;
    for (int r = 0; r < 100 && center < 0; r++)
        for (int dz = -r; dz <= r && center < 0; dz++)
            for (int dx = -r; dx <= r; dx++) {
                if (abs(dx) != r && abs(dz) != r) continue;
                int x = WX / 2 + dx, z = WZ / 2 + dz;
                if (x < 0 || x >= WX || z < 0 || z >= WZ) continue;
                if (!lay_water[x + WX * z]) { center = x + WX * z; break; }
            }
    lay_fill(0);
    if (center < 0 || !lay_mark[center]) return 1000;
    int total = 0, lost = 0;
    for (int i = 0; i < WX * WZ; i++)
        if (!lay_water[i]) { total++; if (!lay_mark[i]) { lay_water[i] = 1; lost++; } }
    /* denize baglanmayan kucuk su cukurlari ve kopuk dere parcalari doldurulur (gol en az 80 hucre) */
    for (int i = 0; i < WX * WZ; i++) {
        if (!lay_water[i] || lay_mark[i]) continue;
        int n = lay_fill(i);
        if (!lay_touch && n < 80) for (int q = 0; q < n; q++) lay_water[lay_q[q]] = 0;
    }
    /* guneydogu kosede duzensiz col */
    for (int z = RIM_W; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            int i = x + WX * z;
            if (lay_water[i]) continue;
            float wx, wz;
            lay_warp(x, z, &wx, &wz);
            float dx = (wx - 0.69f * WX) / (0.26f * WX), dz = (wz - 0.70f * WZ) / (0.26f * WZ);
            float dd = 1.0f - sqrtf(dx * dx + dz * dz) + (fbm2(wx * 0.03f + 900, wz * 0.03f + 900) - 0.5f) * 1.2f;
            if (dd > 0.50f) lay_zone[i] = 1;
        }
    return total ? lost * 1000 / total : 0;
}
static void make_layout(void) {
    /* ana kara cok kopuk cikarsa (ya da orta kuzey seride baglanmazsa) once akarsular, sonra goller kaldirilarak yeniden denenir */
    if (lay_build(1, 1) > 40 && lay_build(0, 1) > 40) lay_build(0, 0);
    dist_field(lay_dw, 1); /* karada: suya uzaklik */
    dist_field(lay_dl, 0); /* suda: karaya uzaklik */
}
/* (x,z) sutununun yuksekligi ve yuzey malzemesi: 0 cim / toprak, 1 kum, 2 cakil */
static void col_info(int x, int z, int *oh, int *osurf) {
    int i = x + WX * z, h, surf = 0;
    float n = fbm2(x * 0.02f, z * 0.02f), m = fbm2(x * 0.008f + 200, z * 0.008f + 200);
    float hn = 27 + (n - 0.5f) * 30 + fmaxf(0, m - 0.55f) * 90;
    if (hn < SEA + 3) hn = SEA + 3;
    if (lay_water[i]) {
        /* sig raf: kiyida tek blok derinlik, acildikca karekok egrisiyle derinlesir (acik denizde ~8 blok) */
        float dl = DFLT(lay_dl[i]);
        float depth = 1.0f;
        if (dl >= 1.5f) depth = 1.0f + 1.3f * sqrtf(dl - 1.0f) + (fbm2(x * 0.06f + 11, z * 0.06f + 5) - 0.5f) * 2.0f;
        if (depth < 1.0f) depth = 1.0f;
        if (depth > 9.0f) depth = 9.0f;
        h = SEA - (int)(depth + 0.5f);
        surf = (dl > 1.5f && vn2(x * 0.13f + 777, z * 0.13f + 777) > 0.76f) ? 2 : 1; /* kum tabanda cakil yamalari */
    } else {
        float dw = DFLT(lay_dw[i]);
        float k = clampf((dw - 1.0f) / 16.0f, 0, 1); k = k * k * (3 - 2 * k); /* kiyidan ice dogru yumusak yukselis */
        float base = SEA + 1;
        if (lay_zone[i] == 1) hn = SEA + 2 + (hn - SEA - 2) * 0.35f;
        h = (int)(base + (hn - base) * k + 0.5f);
        /* kumsal genisligi kiyi boyunca degisir: bazen genis kumsal, bazen dogrudan cimli kiyi */
        float bw = (fbm2(x * 0.04f + 400, z * 0.04f + 400) - 0.43f) * 36.0f + (vn2(x * 0.2f + 40, z * 0.2f + 60) - 0.5f) * 2.5f;
        if (lay_zone[i] == 1 || dw <= bw) surf = 1;
        if (dw <= 2.3f && vn2(x * 0.15f + 31, z * 0.15f + 53) > 0.78f) surf = 2; /* su kenarinda cakil seritleri */
        if (surf && dw < 2.4f) h = SEA; /* kumsalin su kenari seridi deniz seviyesinde: suya yumusak giris, dik basamak yok */
    }
    if (h < 3) h = 3;
    if (h > 56) h = 56;
    *oh = h; *osurf = surf;
}
static void gen_world(u32 sd) {
    seed = sd; rngs = sd ^ 0x9E3779B9u;
    memset(world, 0, NW);
    make_layout();
    for (int z = 0; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            int h, surf;
            col_info(x, z, &h, &surf);
            hmap[x + WX * z] = h;
            for (int y = 0; y <= h; y++) {
                u8 b;
                if (y == 0) b = BEDROCK;
                else if (y < h - 3) {
                    b = STONE;
                    if (y > 3 && y < h - 1) {
                        float c1 = vn3(x * 0.07f, y * 0.1f, z * 0.07f);
                        float c2 = vn3(x * 0.07f + 43, y * 0.1f + 17, z * 0.07f + 91);
                        if (fabsf(c1 - 0.5f) < 0.055f && fabsf(c2 - 0.5f) < 0.055f) b = AIR;
                    }
                    if (b == STONE) {
                        u32 r = rnd() % 1000;
                        if (r < 14) b = COAL;
                        else if (r < 22 && y < 36) b = IRON;
                        else if (r < 26 && y < 20) b = GOLD;
                        else if (r < 28 && y < 13) b = DIAMOND;
                        else if (r < 40) b = GRAVEL;
                    }
                } else if (y < h) b = surf == 1 ? SAND : (surf == 2 ? GRAVEL : DIRT);
                else {
                    if (surf == 1) b = SAND;
                    else if (surf == 2) b = GRAVEL;
                    else if (h > 44) b = SNOW;
                    else b = GRASS;
                }
                world[IDX(x, y, z)] = b;
            }
            for (int y = h + 1; y <= SEA; y++) world[IDX(x, y, z)] = WATER;
        }
    /* agaclar */
    for (int z = 3; z < WZ - 3; z++)
        for (int x = 3; x < WX - 3; x++) {
            int h = hmap[x + WX * z];
            if (world[IDX(x, h, z)] != GRASS || rnd() % 90 != 0) continue;
            int th = 4 + rnd() % 3;
            if (h + th + 2 >= WY) continue;
            for (int dy = th - 2; dy <= th + 1; dy++) {
                int r = dy >= th ? 1 : 2;
                for (int dz = -r; dz <= r; dz++)
                    for (int dx = -r; dx <= r; dx++) {
                        if (r == 2 && abs(dx) == 2 && abs(dz) == 2 && (rnd() & 1)) continue;
                        if (world[IDX(x + dx, h + dy, z + dz)] == AIR) world[IDX(x + dx, h + dy, z + dz)] = LEAVES;
                    }
            }
            for (int dy = 1; dy <= th; dy++) world[IDX(x, h + dy, z)] = LOG;
        }
    /* cim, cicek, kaktus */
    for (int z = 1; z < WZ - 1; z++)
        for (int x = 1; x < WX - 1; x++) {
            int h = hmap[x + WX * z];
            if (h >= WY - 5 || world[IDX(x, h + 1, z)] != AIR) continue;
            u8 g = world[IDX(x, h, z)];
            if (g == GRASS) {
                u32 q = rnd() % 100;
                float patch = vn2(x * 0.11f + 500, z * 0.11f + 500);
                if (q < (patch > 0.6f ? 30u : 3u)) world[IDX(x, h + 1, z)] = TALLGRASS;
                else if (q >= 98) world[IDX(x, h + 1, z)] = (vn2(x * 0.05f, z * 0.05f) > 0.5f) ? ROSE : DANDY;
            } else if (g == SAND && h > SEA + 1 && lay_zone[x + WX * z] == 1 && rnd() % 60 == 0) {
                int th = 1 + rnd() % 3;
                for (int dy = 1; dy <= th; dy++) world[IDX(x, h + dy, z)] = CACTUS;
            }
        }
    for (int z = 0; z < WZ; z++) for (int x = 0; x < WX; x++) update_top(x, z);
}

/* ---------------- oyun durumu ---------------- */
typedef struct { float x, y, z, vx, vy, vz; int ground; float impact; } Ent;
typedef struct { u8 id, n; u16 d; } Slot; /* d = asinma (dayaniklilik) */
typedef struct { int alive, type; Ent e; float yaw, hp, hurt, timer, dx, dz, atk, anim, panic, shorn, voice, stepT; } Mob;
enum { MOB_PIG, MOB_ZOMBIE, MOB_SHEERHA, MOB_SHEEP };
typedef struct { int alive; u8 id, n; u16 d; Ent e; float age, delay; } Item;
#define MAXMOB 18
#define MAXITEM 96
enum { ST_PLAY, ST_MENU, ST_INV, ST_DEAD, ST_HELP, ST_TITLE, ST_CRAFT, ST_SLEEP, ST_CHEST };
typedef struct { u8 used, dim; short x, y, z; Slot s[27]; } Chest;
#define MAXCHEST 64
/* magara kapisi: (x,y,z) = kapi aciklginin orta alt hucresi; state 0 kapali, 1 aciliyor, 2 acik */
typedef struct { int on, x, y, z, state; float t; } Gate;
typedef struct { int on, x, y, z; } Ruin;
static Chest chests[MAXCHEST];
static Gate cave;
static Ruin ruin;
static int open_ch = -1, chest_cur, portal_latch, told_cave, told_ruin;
static float portal_t, fade_in;

static Ent pl;
static float yaw, pitch, hp = 20, airt = 10, inv_t, atkcd, brkcd, placecd, brk_p, nameT, gt, lastStart = -9, spawnT = 3;
static int mode, flying, sprint, hot, state = ST_PLAY, headW;
static int brk_x = -1, brk_y, brk_z;
static Slot inv[36];
static Mob mobs[MAXMOB];
static Item items[MAXITEM];
static float dayT = 0.2f, dayf = 1;
static int timeMode, rdist = 5, lookSens = 3;
static float spawnx, spawny, spawnz;
static char msg[64];
static float msgT;
static int menuSel, invTab, invCur, invHeld = -1, palCur, recCur;
static float food = 20, sat = 5, exh, starveT, eatT, swingP, equipT, bobT, handSpd, fovAdd, eyeH = 1.62f;
static int sneak, titSel, titMsg, lastHot = -1;
static u8 lastHotId;
static u16 add_d, spawn_d;
static int autoJump = 1, showInfo, drawnSecs, npal;
static u8 pal[NB];
static float drownT, cactusT, sleepT, eatSndT;
static int bedSet, bedX, bedY, bedZ, craftSt, useLock, wasInWater, stepN;
static float wspawnx, wspawny, wspawnz; /* dunyanin dogma noktasi (yatak yoksa) */
static const char *hint, *mobTag; /* mobTag: nisan alinan mobun adi */
static int fwdHeld;
static float fwdTap = -9;

/* ---- KARA SHEERHA (karanlik dunya boss'u): durum ve onceden bildirimler ---- */
#define BOSS_HP 260.0f
#define BOSS_R 1.75f      /* govde yatay yaricapi */
#define ARENA_R 20        /* arena zemini yaricapi */
#define ALERT_R 34.0f     /* uyurken sesin duyuldugu mesafe */
enum { BS_SLEEP, BS_WAKE, BS_HUNT, BS_BLINK, BS_STARE, BS_LEAVE, BS_SETTLE, BS_ROAR, BS_FIGHT, BS_DEAD };
enum { BA_NONE, BA_LASER, BA_REV, BA_RUSH, BA_REST };
typedef struct {
    int on, dead, state, atk, phase2, sub, hitDone, moved, told, sleepy, combo, last, beamHit, beamOn;
    int cx, cy, cz;                 /* arena merkezi (blok) ve ayakta durulan seviye */
    float x, y, z, yaw, hp, t, at, rise, rear, alert, heard, quiet, cool, hurt, light, shk, shake;
    float sx, sz, tx, tz, wander, wheel, stepT, snore, burnT, aimP, beamLen, dirx, dirz;
    float rushLeft, rushTot, restLen, bump, vuln, lsnd, openM, far;
    float ltx, lty, ltz;            /* lazerin gecikmeli takip ettigi hedef nokta */
} Boss;
static Boss boss;
static void boss_noise(float amt);
static int boss_ray(float reach, float *dist);
static void boss_hit(float dmg);
static void boss_blast(int cx, int cy, int cz);

/* ---- FINAL: portala cekirdek atma, dunyanin yikilisi, VOID boyutu ve KARA SEYTAN ---- */
#define VOID_X (WX / 2)
#define VOID_Z (WZ / 2)
#define VOID_Y 30          /* orta adanin yuzey seviyesi */
typedef struct {
    int stage;             /* 0 yok, 1 portal bozuk, 2 dunya cokuyor */
    int softland;          /* void'e dusus: yavas dusus (inince agir carpma efekti) */
    int told;              /* "kacacak yer kalmadi" uyarisi verildi mi */
    float t, cd, glitch, flash, shake, ringR, rumbleT;
    float rmax;            /* yikilis yaricapi: en uzak kenardan baslar, merkeze kuculur */
    float fallT;           /* yikilista dibe dustukten sonra gecen sure (0 = henuz dusmedi) */
} Fin;
#define DEVIL_HP 240.0f
typedef struct {
    int on, atk, hand, started, told, rr, dead, phase2, hhand;
    float t, rise, x, y, z, yaw, roar, cool, at, ax, az, gy, tcool;
    float hp, hurt, deadT, hitSnd;
    float h[2][3];         /* iki elin dunya konumu */
    /* kafa saldirisi: x,y,z kafanin ESKI YERI, hx,hy,hz kafanin o anki konumu */
    int hs, hroar;         /* HS_* durumu; hroar: sersemledikten sonra donunce bagiracak */
    float hx, hy, hz, hyaw, ht, hcool, boost;
    float tx, ty, tz;      /* isirmak icin kafa merkezinin hedefi */
    float sx, sy, sz;      /* vuruldugu andaki konum (sarsinti animasyonu) */
} Devil;
enum { HS_IDLE, HS_CHARGE, HS_FLY, HS_STUN, HS_BACK, HS_ROAR };
#define HEAD_CHARGE_T 1.7f   /* sarj suresi */
#define HEAD_STUN_T 4.0f     /* sersemleme: vurma firsati */
#define HEAD_ROAR_T 1.8f
#define HEAD_BOOST_T 6.0f    /* kukremeden sonraki kisa hizlanma */
#define HEAD_BOOST_K 1.18f
#define HEAD_REACH 12.0f     /* kafa cok buyuk: normalden uzaktan vurulur */
#define HEAD_FRONT 12.0f     /* kafa merkezinden agzin onune */
#define HEAD_DROP 9.5f       /* agiz, kafa merkezinin bu kadar altinda */
static Fin fin;
static Devil dev;
static int void_done;      /* dunya bir kez yikildi: karanlik dunya artik yok */
static float void_t;
static void finale_core(void);
static void devil_start(int resumed);
static void devil_hit(int h, float dmg);
static int devil_ray(float reach, float *dist, int *which);

static void say(const char *s) { strncpy(msg, s, 63); msg[63] = 0; msgT = 2.5f; }

/* ---- envanter ---- */
static int maxs(u8 id) { return ((id >= TOOL0 && id <= TOOL_LAST) || id == FSTEEL || id == SHEARS || is_bed(id) || id == HOE || id == BUCKET || id == WBUCKET) ? 1 : 64; }
static int add_item(u8 id, int n) {
    int mx = maxs(id);
    for (int i = 0; i < 36 && n > 0; i++)
        if (inv[i].id == id && inv[i].n < mx) { int t = mx - inv[i].n; if (t > n) t = n; inv[i].n += t; n -= t; }
    for (int i = 0; i < 36 && n > 0; i++)
        if (!inv[i].id) { int t = n > mx ? mx : n; inv[i].id = id; inv[i].n = t; inv[i].d = add_d; n -= t; }
    add_d = 0;
    return n;
}
static int count_item(u8 id) { int c = 0; for (int i = 0; i < 36; i++) if (inv[i].id == id) c += inv[i].n; return c; }
static void remove_item(u8 id, int n) {
    for (int i = 35; i >= 0 && n > 0; i--)
        if (inv[i].id == id) { int t = inv[i].n < n ? inv[i].n : n; inv[i].n -= t; n -= t; if (!inv[i].n) inv[i].id = 0; }
}
static int vis_slot_order(int c) { return c < 27 ? 9 + c : c - 27; }
static void starter_kit(void) {
    static const u8 k[9] = {GRASS, DIRT, STONE, COBBLE, PLANKS, LOG, SAND, GLASS, TNT};
    memset(inv, 0, sizeof(inv));
    for (int i = 0; i < 9; i++) { inv[i].id = k[i]; inv[i].n = 64; }
}
/* st: 0 = her yerde, 1 = calisma masasi yakininda, 2 = ocak yakininda */
typedef struct { u8 a, an, b, bn, out, on, st; } Rec;
static const Rec REC[] = {
    {LOG,1,0,0,PLANKS,4,0}, {PLANKS,2,0,0,STICK,4,0}, {PLANKS,4,0,0,WORKBENCH,1,0},
    {INGOT_I,1,FLINT,1,FSTEEL,1,0}, {COBBLE,8,0,0,FURNACE,1,1},
    {WOOL,3,PLANKS,3,BED,1,1}, {INGOT_I,2,0,0,SHEARS,1,1},
    {IRON,1,COAL,1,INGOT_I,1,2}, {GOLD,1,COAL,1,INGOT_G,1,2}, {PORK,1,COAL,1,COOKED,1,2},
    {SAND,1,COAL,1,GLASS,1,2}, {COBBLE,1,COAL,1,STONE,1,2}, {PLANKS,3,STICK,2,TOOL0+0,1,1}, {COBBLE,3,STICK,2,TOOL0+1,1,1}, {INGOT_I,3,STICK,2,TOOL0+2,1,1}, {DIAMOND,3,STICK,2,TOOL0+3,1,1},
    {PLANKS,3,STICK,2,TOOL0+4,1,1}, {COBBLE,3,STICK,2,TOOL0+5,1,1}, {INGOT_I,3,STICK,2,TOOL0+6,1,1}, {DIAMOND,3,STICK,2,TOOL0+7,1,1},
    {PLANKS,1,STICK,2,TOOL0+8,1,1}, {COBBLE,1,STICK,2,TOOL0+9,1,1}, {INGOT_I,1,STICK,2,TOOL0+10,1,1}, {DIAMOND,1,STICK,2,TOOL0+11,1,1},
    {PLANKS,2,STICK,1,TOOL0+12,1,1}, {COBBLE,2,STICK,1,TOOL0+13,1,1}, {INGOT_I,2,STICK,1,TOOL0+14,1,1}, {DIAMOND,2,STICK,1,TOOL0+15,1,1},
    {STONE,4,0,0,BRICK,4,1}, {PLANKS,6,0,0,BOOKS,1,1}, {POWDER,3,SAND,2,TNT,1,1},
    {INGOT_G,1,COAL,1,GLOW,2,1}, {GRAVEL,2,0,0,COBBLE,2,0},
    {SAND,4,0,0,SANDSTONE,4,0}, {STONE,2,COBBLE,2,SBRICK,4,1},
    {PLANKS,8,0,0,CHEST,1,1}, {PLANKS,6,0,0,DOOR,1,1}, {PLANKS,2,STICK,2,HOE,1,1}, {WHEATI,3,0,0,BREAD,1,0},
    {INGOT_I,3,0,0,BUCKET,1,1}, {INGOT_G,4,0,0,GOLDB,1,1},
    {DIAMOND,4,OBSID,6,KEYCORE,1,1}
};
#define NREC ((int)(sizeof(REC) / sizeof(REC[0])))
static int near_block(u8 blk, int rad) {
    int cx = (int)floorf(pl.x), cy = (int)floorf(pl.y + 1), cz = (int)floorf(pl.z);
    for (int y = cy - rad; y <= cy + rad; y++) for (int z = cz - rad; z <= cz + rad; z++) for (int x = cx - rad; x <= cx + rad; x++)
        if (gb(x, y, z) == blk) return 1;
    return 0;
}
static int st_ok(int st) { return st == 0 || (st == 1 && near_block(WORKBENCH, 4)) || (st == 2 && near_block(FURNACE, 4)); }

static void craft(const Rec *r, int station) {
    if (mode == 1) { /* hayatta kalma: istasyon ve malzeme gerekir; yaraticida bedava */
        if (r->st != station && !st_ok(r->st)) { say(r->st == 1 ? "CALISMA MASASI GEREKLI" : "OCAK GEREKLI"); return; }
        if (count_item(r->a) < r->an || (r->b && count_item(r->b) < r->bn)) { say("MALZEME YETERSIZ"); return; }
    }
    Slot back[36];
    memcpy(back, inv, sizeof(inv));
    if (mode == 1) { remove_item(r->a, r->an); if (r->b) remove_item(r->b, r->bn); }
    if (add_item(r->out, r->on)) { memcpy(inv, back, sizeof(inv)); say("ENVANTER DOLU"); }
    else { char b[48]; snprintf(b, sizeof(b), "%d %s", r->on, BI[r->out].n); say(b); snd(SN_CRAFT, 0.7f, 1.0f); }
}
/* menude gosterilen tarifler: 0 = hepsi, 1 = calisma masasi, 2 = ocak */
static int rlist[NREC], nrl;
static void build_recipes(int station) {
    nrl = 0;
    for (int i = 0; i < NREC; i++)
        if (!station || (station == 2 ? REC[i].st == 2 : REC[i].st != 2)) rlist[nrl++] = i;
}
/* envanterde tasi / yer degistir / ayni turu birlestir */
static void inv_pick(int s) {
    if (invHeld < 0) { if (inv[s].id) invHeld = s; return; }
    if (s != invHeld && inv[s].id == inv[invHeld].id && inv[s].n < maxs(inv[s].id)) {
        int t = maxs(inv[s].id) - inv[s].n;
        if (t > inv[invHeld].n) t = inv[invHeld].n;
        inv[s].n += t; inv[invHeld].n -= t;
        if (!inv[invHeld].n) memset(&inv[invHeld], 0, sizeof(Slot));
    } else { Slot t = inv[s]; inv[s] = inv[invHeld]; inv[invHeld] = t; }
    invHeld = -1;
}
static void inv_split(int s) {
    if (!inv[s].id || inv[s].n < 2) return;
    for (int i = 0; i < 36; i++) {
        int k = vis_slot_order(i);
        if (!inv[k].id) { int h = inv[s].n / 2; inv[k] = inv[s]; inv[k].n = h; inv[s].n -= h; return; }
    }
    say("BOS KUTU YOK");
}

/* ---- carpisma ---- */
static int partial_b(u8 b) { return is_bed(b) || is_chest(b) || is_door(b) || b == ALTAR; }
static int box_hit(float x, float y, float z, float hw, float h) {
    int x0 = (int)floorf(x - hw), x1 = (int)floorf(x + hw);
    int y0 = (int)floorf(y), y1 = (int)floorf(y + h);
    int z0 = (int)floorf(z - hw), z1 = (int)floorf(z + hw);
    for (int j = y0; j <= y1; j++) for (int k = z0; k <= z1; k++) for (int i = x0; i <= x1; i++)
    {
        u8 b = gb(i, j, k);
        if (!solid_b(b)) continue;
        if (!partial_b(b)) return 1;
        float q[6]; block_box(b, q);
        if (x + hw > i + q[0] && x - hw < i + q[3] && z + hw > k + q[2] && z - hw < k + q[5] && y + h > j + q[1] && y < j + q[4]) return 1;
    }
    return 0;
}
/* ayaklarin ustune inecegi en yuksek yuzey (yoksa mevcut yukseklik) */
static float floor_height(float x, float ny, float z, float hw, float cur) {
    float best = -1000;
    for (int j = (int)floorf(ny); j <= (int)floorf(cur); j++)
        for (int k = (int)floorf(z - hw); k <= (int)floorf(z + hw); k++)
            for (int i = (int)floorf(x - hw); i <= (int)floorf(x + hw); i++) {
                u8 b = gb(i, j, k);
                if (!solid_b(b)) continue;
                float q[6]; block_box(b, q);
                if (!(x + hw > i + q[0] && x - hw < i + q[3] && z + hw > k + q[2] && z - hw < k + q[5])) continue;
                float top = j + q[4];
                if (top <= cur + 0.001f && top > best) best = top;
            }
    return best > -999 ? best : cur;
}
/* blogun icinde kalan varlik (ustune kum dustu vb.) bir ust bosluga cikarilir */
static void unstick(Ent *e, float hw, float h) {
    if (!box_hit(e->x, e->y + 0.01f, e->z, hw - 0.01f, h - 0.02f)) return;
    float ny = floorf(e->y) + 1.0f;
    if (!box_hit(e->x, ny, e->z, hw, h)) { e->y = ny; e->vy = 0; }
}
static int phys_move(Ent *e, float hw, float h, float dt) {
    int blocked = 0;
    float nx = e->x + e->vx * dt;
    if (!box_hit(nx, e->y, e->z, hw, h)) e->x = nx; else { e->vx = 0; blocked = 1; }
    float nz = e->z + e->vz * dt;
    if (!box_hit(e->x, e->y, nz, hw, h)) e->z = nz; else { e->vz = 0; blocked = 1; }
    float ny = e->y + e->vy * dt;
    e->ground = 0;
    if (!box_hit(e->x, ny, e->z, hw, h)) e->y = ny;
    else {
        if (e->vy < 0) { e->ground = 1; e->impact = e->vy; e->y = floor_height(e->x, ny, e->z, hw, e->y); }
        e->vy = 0;
    }
    return blocked;
}

/* ---- esya / patlama ---- */
static void snd_at(int id, float x, float y, float z, float vol, float pitch);
static void spawn_item(u8 id, float x, float y, float z, float vx, float vy, float vz, float delay) {
    for (int i = 0; i < MAXITEM; i++)
        if (!items[i].alive) {
            Item *it = &items[i];
            memset(it, 0, sizeof(*it));
            it->alive = 1; it->id = id; it->n = 1; it->e.x = x; it->e.y = y; it->e.z = z;
            it->e.vx = vx; it->e.vy = vy; it->e.vz = vz; it->delay = delay;
            it->d = spawn_d; spawn_d = 0;
            return;
        }
}
static void hurt(float d) {
    if (mode == 0 || inv_t > 0 || state == ST_DEAD) return;
    hp -= d; inv_t = 0.5f;
    snd(SN_HURT, 0.9f, 0.9f + rndf() * 0.2f);
    if (hp <= 0) { hp = 0; state = ST_DEAD; }
}
/* ---- degisiklik kuyruklari: su akisi ve dusen bloklar yalnizca komsusu degisince calisir ---- */
#define QMAX 4096
typedef struct { int a[2][QMAX]; int n, cur; u8 bit[NW / 8]; } Queue;
static Queue wq, gq;
static void q_push(Queue *q, int i) {
    if ((q->bit[i >> 3] & (1 << (i & 7))) || q->n >= QMAX) return;
    q->bit[i >> 3] |= 1 << (i & 7);
    q->a[q->cur][q->n++] = i;
}
static void q_clear(Queue *q) { q->n = 0; memset(q->bit, 0, sizeof(q->bit)); }
static void q_run(Queue *q, void (*fn)(int, int, int), int cap) {
    int n = q->n, c = q->cur;
    q->cur ^= 1; q->n = 0;
    for (int k = 0; k < n; k++) { int i = q->a[c][k]; q->bit[i >> 3] &= ~(1 << (i & 7)); }
    for (int k = 0; k < n; k++) {
        int i = q->a[c][k];
        if (k < cap) fn(i % WX, i / (WX * WZ), (i / WX) % WZ);
        else q_push(q, i);
    }
}
static void phys_notify(int x, int y, int z) {
    static const int D[7][3] = {{0,0,0},{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}};
    for (int k = 0; k < 7; k++) {
        int a = x + D[k][0], b = y + D[k][1], c = z + D[k][2];
        if (!inb(a, b, c)) continue;
        u8 v = world[IDX(a, b, c)];
        if (is_water(v)) q_push(&wq, IDX(a, b, c));
        else if (falls(v)) q_push(&gq, IDX(a, b, c));
    }
}

static u8 drop_of(u8 b) {
    if (is_bed(b)) return BED;
    if (is_chest(b)) return CHEST;
    if (is_door(b)) return DOOR;
    if (is_farm(b)) return DIRT;
    return b == STONE ? COBBLE : (b == GRASS ? DIRT : b);
}
static void spawn_stack(u8 id, int n, int d, float x, float y, float z) {
    spawn_d = d;
    for (int i = 0; i < MAXITEM; i++)
        if (!items[i].alive) {
            spawn_item(id, x, y, z, rndf() * 2 - 1, 2.5f, rndf() * 2 - 1, 0.4f);
            items[i].n = n;
            return;
        }
    spawn_d = 0;
}
/* bitki / ekin kirilinca birakilanlar (yalnizca hayatta kalma) */
static void plant_drop(int x, int y, int z, u8 b) {
    if (mode != 1) return;
    float cx = x + .5f, cy = y + .3f, cz = z + .5f;
    if (b >= WHEAT && b <= WHEAT_LAST) {
        if (b == WHEAT_LAST) { spawn_stack(WHEATI, 1, 0, cx, cy, cz); spawn_stack(SEEDS, 1 + rnd() % 3, 0, cx, cy, cz); }
        else spawn_stack(SEEDS, 1, 0, cx, cy, cz);
    } else if (b >= CARROT && b <= CARROT_LAST) spawn_stack(CARROTI, b == CARROT_LAST ? 2 + rnd() % 3 : 1, 0, cx, cy, cz);
    else if (b == TALLGRASS) {
        float q = rndf();
        if (q < 0.35f) spawn_stack(SEEDS, 1, 0, cx, cy, cz);
        else if (q < 0.41f) spawn_stack(STICK, 1, 0, cx, cy, cz);
    } else if (b == ROSE || b == DANDY) spawn_stack(b, 1, 0, cx, cy, cz);
}

/* ---- sandik ---- */
static Chest *chest_at(int x, int y, int z) {
    for (int i = 0; i < MAXCHEST; i++)
        if (chests[i].used && chests[i].dim == cur_dim && chests[i].x == x && chests[i].y == y && chests[i].z == z) return &chests[i];
    return NULL;
}
static Chest *chest_new(int x, int y, int z) {
    Chest *c = chest_at(x, y, z);
    if (c) return c;
    for (int i = 0; i < MAXCHEST; i++)
        if (!chests[i].used) {
            c = &chests[i];
            memset(c, 0, sizeof(*c));
            c->used = 1; c->dim = cur_dim; c->x = x; c->y = y; c->z = z;
            return c;
        }
    return NULL;
}
static void chest_spill(int x, int y, int z) {
    Chest *c = chest_at(x, y, z);
    if (!c) return;
    for (int k = 0; k < 27; k++)
        if (c->s[k].id && c->s[k].n) spawn_stack(c->s[k].id, c->s[k].n, c->s[k].d, x + .5f, y + .5f, z + .5f);
    c->used = 0;
}

/* ---- dusen kum ve cakil ---- */
typedef struct { int on; u8 id; int x, z; float y, vy; } Fall;
#define MAXFALL 160
static Fall fallers[MAXFALL];
static int fall_into(u8 b) { return b == AIR || is_water(b) || b == FIRE || is_plant(b); }
static void grav_check(int x, int y, int z) {
    u8 b = gb(x, y, z);
    if (!falls(b) || y <= 0 || !fall_into(gb(x, y - 1, z))) return;
    for (int i = 0; i < MAXFALL; i++)
        if (!fallers[i].on) {
            Fall *f = &fallers[i];
            f->on = 1; f->id = b; f->x = x; f->z = z; f->y = (float)y; f->vy = 0;
            sb(x, y, z, AIR);
            return;
        }
    q_push(&gq, IDX(x, y, z)); /* yer acilinca yeniden denenir */
}
static void fall_land(Fall *f, int y) {
    while (y < WY - 1 && !fall_into(gb(f->x, y, f->z)) && falls(gb(f->x, y, f->z))) y++;
    u8 t = gb(f->x, y, f->z);
    f->on = 0;
    if (fall_into(t) && inb(f->x, y, f->z)) {
        if (is_plant(t)) plant_drop(f->x, y, f->z, t);
        sb(f->x, y, f->z, f->id);
        snd_at(SN_SAND, f->x + .5f, y + .5f, f->z + .5f, 0.45f, 0.75f);
    } else spawn_stack(f->id, 1, 0, f->x + .5f, y + .5f, f->z + .5f);
}
static void update_fall(float dt) {
    for (int i = 0; i < MAXFALL; i++) {
        Fall *f = &fallers[i];
        if (!f->on) continue;
        float term = is_water(gb(f->x, (int)floorf(f->y + 0.5f), f->z)) ? -2.0f : -6.0f; /* yavas, gozle izlenebilir */
        f->vy -= 11.0f * dt;
        if (f->vy < term) f->vy = term;
        float ny = f->y + f->vy * dt;
        int cy = (int)floorf(ny);
        if (cy < 0 || !fall_into(gb(f->x, cy, f->z))) fall_land(f, cy + 1);
        else f->y = ny;
    }
}
/* kayit / boyut degisimi oncesi havadaki bloklar yerine oturtulur (alttan baslayarak) */
static void fall_land_all(void) {
    for (;;) {
        int best = -1;
        for (int i = 0; i < MAXFALL; i++) if (fallers[i].on && (best < 0 || fallers[i].y < fallers[best].y)) best = i;
        if (best < 0) return;
        Fall *f = &fallers[best];
        int y = (int)floorf(f->y);
        while (y > 0 && fall_into(gb(f->x, y - 1, f->z))) y--;
        fall_land(f, y);
    }
}

/* ---- akan su ----
 * WATER kaynaktir (seviye 8). Akan su seviyesi her blokta bir azalir, asagi akar,
 * destegi kesilirse kurur; iki kaynagin arasi yeni kaynak olur. */
static int wlevel(u8 b) { return (b == WATER || b == WFALL) ? 8 : (is_water(b) ? b - WFLOW + 1 : 0); }
static int water_replaces(u8 b) { return b == AIR || b == FIRE || is_plant(b); }
static const int HD[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};
static void set_water(int x, int y, int z, u8 b) {
    if (!inb(x, y, z)) return;
    u8 old = gb(x, y, z);
    sb_bg = 1;
    if (is_plant(old)) plant_drop(x, y, z, old);
    sb(x, y, z, b);
    sb_bg = 0;
}
static void water_update(int x, int y, int z) {
    u8 b = gb(x, y, z);
    if (!is_water(b)) return;
    if (b != WATER) {
        u8 want = AIR;
        if (is_water(gb(x, y + 1, z))) want = WFALL;
        else {
            int best = 0, src = 0;
            for (int d = 0; d < 4; d++) {
                int nx = x + HD[d][0], nz = z + HD[d][1];
                u8 n = gb(nx, y, nz);
                if (!is_water(n)) continue;
                if (n == WATER) src++;
                else { /* havada dusen su yana beslemez */
                    u8 u = gb(nx, y - 1, nz);
                    if (water_replaces(u) || (is_water(u) && u != WATER)) continue;
                }
                if (wlevel(n) > best) best = wlevel(n);
            }
            u8 under = gb(x, y - 1, z);
            if (src >= 2 && (solid_b(under) || under == WATER)) want = WATER;
            else if (best > 1) want = WFLOW + best - 2;
        }
        if (want != b) { set_water(x, y, z, want); return; }
    }
    if (y <= 0) return;
    u8 under = gb(x, y - 1, z);
    if (water_replaces(under) || (is_water(under) && under != WATER && under != WFALL)) {
        set_water(x, y - 1, z, WFALL);
        if (b != WATER) return;
    } else if (under == WFALL && b != WATER) return;
    int lv = (b == WATER || b == WFALL) ? 7 : wlevel(b) - 1;
    if (lv <= 0) return;
    for (int d = 0; d < 4; d++) {
        int nx = x + HD[d][0], nz = z + HD[d][1];
        u8 n = gb(nx, y, nz);
        if (water_replaces(n) || (is_water(n) && n != WATER && wlevel(n) < lv)) set_water(nx, y, nz, WFLOW + lv - 1);
    }
}
/* (x,y,z) noktasindaki akintinin yonu; durgun suda sifir */
static void water_flow(float px, float py, float pz, float *fx, float *fz) {
    int x = (int)floorf(px), y = (int)floorf(py), z = (int)floorf(pz);
    *fx = *fz = 0;
    u8 b = gb(x, y, z);
    if (!is_water(b)) return;
    int lv = wlevel(b);
    for (int d = 0; d < 4; d++) {
        u8 n = gb(x + HD[d][0], y, z + HD[d][1]);
        int diff;
        if (is_water(n)) diff = lv - wlevel(n);
        else if (!solid_b(n) && is_water(gb(x + HD[d][0], y - 1, z + HD[d][1]))) diff = lv;
        else continue;
        *fx += HD[d][0] * diff; *fz += HD[d][1] * diff;
    }
    float l = sqrtf(*fx * *fx + *fz * *fz);
    if (l > 0) { *fx /= l; *fz /= l; }
}
/* nokta suyun icinde mi (akan suyun alcak yuzeyi hesaba katilir) */
static int in_water(float px, float py, float pz) {
    int x = (int)floorf(px), y = (int)floorf(py), z = (int)floorf(pz);
    u8 b = gb(x, y, z);
    if (!is_water(b)) return 0;
    return is_water(gb(x, y + 1, z)) || (py - y) * 256 < water_h(b);
}

/* ---- tarim: tarla nemi ve ekin buyumesi ---- */
typedef struct { int on, idx; float t, last; } Farm;
#define MAXFARM 512
static Farm farms[MAXFARM];
static int farm_cur;
static void farm_add(int idx) {
    int slot = -1;
    for (int i = 0; i < MAXFARM; i++) {
        if (farms[i].on && farms[i].idx == idx) return;
        if (!farms[i].on && slot < 0) slot = i;
    }
    if (slot >= 0) { farms[slot].on = 1; farms[slot].idx = idx; farms[slot].t = 0; farms[slot].last = gt; }
}
static int farm_wet(int x, int y, int z) {
    for (int dy = 0; dy <= 1; dy++)
        for (int dz = -4; dz <= 4; dz++)
            for (int dx = -4; dx <= 4; dx++)
                if (is_water(gb(x + dx, y + dy, z + dz))) return 1;
    return 0;
}
static void farm_tick(void) {
    for (int k = 0; k < 16; k++) {
        Farm *f = &farms[farm_cur];
        farm_cur = (farm_cur + 1) % MAXFARM;
        if (!f->on) continue;
        float el = gt - f->last;
        f->last = gt;
        int x = f->idx % WX, y = f->idx / (WX * WZ), z = (f->idx / WX) % WZ;
        u8 b = gb(x, y, z);
        if (!is_farm(b)) { f->on = 0; continue; }
        int wet = farm_wet(x, y, z);
        sb_bg = 1;
        sb(x, y, z, wet ? FARM_WET : FARM);
        u8 up = gb(x, y + 1, z);
        if (is_crop(up) && ((up - WHEAT) & 3) < 3) { /* sulu tarlada asama basina ~18 sn */
            f->t += el * (wet ? 1.0f : 0.35f);
            if (f->t >= 15.0f + (hsh(x, y, z) & 7)) { f->t = 0; sb(x, y + 1, z, up + 1); }
        } else f->t = 0;
        sb_bg = 0;
    }
}
/* dunya yuklenince / boyut degisince listeler yeniden kurulur */
static void sim_rescan(void) {
    q_clear(&wq); q_clear(&gq);
    memset(farms, 0, sizeof(farms)); memset(fallers, 0, sizeof(fallers)); farm_cur = 0;
    for (int i = 0; i < NW; i++) {
        u8 b = world[i];
        if (is_farm(b)) farm_add(i);
        else if (is_water(b) && b != WATER) q_push(&wq, i);
    }
}

/* ---- blok degisince komsulara etkisi ---- */
/* ---- Zigher portali: obsidyen cerceve + ates ---- */
static int zp_air(u8 b) { return b == AIR || b == FIRE; }
static int zp_frm(u8 b) { return b == OBSID || b == CRYOBS; }
/* (x,y,z) bos hucresinden baslayip ic bosluklu dikdortgen cerceve arar. ax: 0 = X duzlemi, 1 = Z duzlemi.
 * Ic bosluk en az 2 genis x 3 yuksek, en cok 8x8; koseler gerekmez. */
static int zp_scan(int x, int y, int z, int ax, int *ox, int *oy, int *oz, int *ow, int *oh) {
    int sx = ax == 0, sz = ax == 1, n = 0, k = 0;
    while (n < 10 && zp_air(gb(x, y - 1, z))) { y--; n++; }
    while (k < 10 && zp_air(gb(x - sx * (k + 1), y, z - sz * (k + 1)))) k++;
    int x0 = x - sx * k, z0 = z - sz * k, w = 1, h = 1;
    while (w < 10 && zp_air(gb(x0 + sx * w, y, z0 + sz * w))) w++;
    while (h < 10 && zp_air(gb(x0, y + h, z0))) h++;
    if (w < 2 || w > 8 || h < 3 || h > 8) return 0;
    for (int i = -1; i <= w; i++)
        for (int j = -1; j <= h; j++) {
            int edge = (i == -1 || i == w || j == -1 || j == h);
            if (edge && (i == -1 || i == w) && (j == -1 || j == h)) continue; /* koseler */
            u8 b = gb(x0 + sx * i, y + j, z0 + sz * i);
            if (edge ? !zp_frm(b) : !zp_air(b)) return 0;
        }
    *ox = x0; *oy = y; *oz = z0; *ow = w; *oh = h;
    return 1;
}
/* (x,y,z) hucresine ates dustu: bir obsidyen cerceve icindeyse portal acilir */
static int zp_light(int x, int y, int z) {
    if (cur_dim == 1 || !zp_air(gb(x, y, z))) return 0;
    for (int ax = 0; ax < 2; ax++) {
        int ox, oy, oz, w, h;
        if (!zp_scan(x, y, z, ax, &ox, &oy, &oz, &w, &h)) continue;
        for (int i = 0; i < w; i++)
            for (int j = 0; j < h; j++) sb(ox + (ax == 0 ? i : 0), oy + j, oz + (ax == 1 ? i : 0), ZPORTAL);
        snd(SN_PORTAL, 1.0f, 1.3f);
        say("ZIGHER PORTALI ACILDI!");
        return 1;
    }
    return 0;
}
/* cerceve blogu kirilinca bitisik portal hucreleri soner */
static void zp_collapse(int x, int y, int z) {
    static int stk[256][3];
    int top = 0;
#define ZP_PUSH(X, Y, Z) do { if (gb(X, Y, Z) == ZPORTAL && top < 256) { sb(X, Y, Z, AIR); stk[top][0] = (X); stk[top][1] = (Y); stk[top][2] = (Z); top++; } } while (0)
    for (int d = 0; d < 6; d++) ZP_PUSH(x + FN[d][0], y + FN[d][1], z + FN[d][2]);
    while (top > 0) {
        top--;
        int cx = stk[top][0], cy = stk[top][1], cz = stk[top][2];
        for (int d = 0; d < 6; d++) ZP_PUSH(cx + FN[d][0], cy + FN[d][1], cz + FN[d][2]);
    }
#undef ZP_PUSH
}
static void block_changed(int x, int y, int z, u8 was, u8 now) {
    if (zp_frm(was) && !zp_frm(now)) zp_collapse(x, y, z);
    u8 up = gb(x, y + 1, z);
    if (is_plant(up) && !can_stay(up, now)) { plant_drop(x, y + 1, z, up); sb(x, y + 1, z, AIR); }
    if (is_door(up) && !((up - DOOR) & 8) && !solid_b(now)) { /* destegi giden kapi dusurulur */
        if (mode == 1) spawn_stack(DOOR, 1, 0, x + .5f, y + 1.5f, z + .5f);
        sb(x, y + 1, z, AIR);
    }
    if (is_bed(was) && !is_bed(now)) { /* yatagin diger yarisi da gider */
        int dir = (was - BED) & 3, head = (was - BED) >= 4;
        int ox = x + (head ? -BDX[dir] : BDX[dir]), oz = z + (head ? -BDZ[dir] : BDZ[dir]);
        if (gb(ox, y, oz) == BED + dir + (head ? 0 : 4)) sb(ox, y, oz, AIR);
    }
    if (is_door(was) && !is_door(now)) { /* kapinin diger yarisi */
        int half = (was - DOOR) & 8, oy = half ? y - 1 : y + 1;
        u8 o = gb(x, oy, z);
        if (is_door(o) && ((o - DOOR) & 8) != half) sb(x, oy, z, AIR);
    }
    if (is_chest(was) && !is_chest(now)) chest_spill(x, y, z);
    if (is_farm(now)) farm_add(IDX(x, y, z));
    if (solid_b(now) && y > 0 && is_farm(gb(x, y - 1, z))) sb(x, y - 1, z, DIRT);
    phys_notify(x, y, z);
}

/* ---- ates / yanan TNT / parcaciklar ---- */
typedef struct { int on, x, y, z; float life, tick; } Fire;
typedef struct { int on; Ent e; float fuse; } PTnt;
typedef struct { int on; float x, y, z, vx, vy, vz, life; u8 id; } Part;
#define MAXFIRE 128
#define MAXPTNT 32
#define MAXPART 96
static Fire fires[MAXFIRE];
static PTnt ptnts[MAXPTNT];
static Part parts[MAXPART];
static int flammable(u8 b) { return b == LOG || b == PLANKS || b == LEAVES || b == BOOKS || b == WORKBENCH || b == WOOL || is_bed(b) || is_plant(b) || is_chest(b) || is_door(b); }
static void reset_entities(void) {
    memset(mobs, 0, sizeof(mobs)); memset(items, 0, sizeof(items));
    memset(fires, 0, sizeof(fires)); memset(ptnts, 0, sizeof(ptnts)); memset(parts, 0, sizeof(parts));
    memset(fallers, 0, sizeof(fallers));
    brk_p = 0; brk_x = -1; eatT = 0; invHeld = -1; open_ch = -1;
}
static void set_fire(int x, int y, int z) {
    for (int i = 0; i < MAXFIRE; i++) if (!fires[i].on) {
        Fire *f = &fires[i];
        f->on = 1; f->x = x; f->y = y; f->z = z; f->life = 2.5f + rndf() * 2.5f; f->tick = 0.3f;
        sb(x, y, z, FIRE);
        zp_light(x, y, z); /* herhangi bir ates obsidyen cerceveyi yakar */
        return;
    }
}
/* dunyadaki bir noktadan gelen ses: uzaklikla kisilir, yone gore saga / sola kayar */
static void snd_at(int id, float x, float y, float z, float vol, float pitch) {
    float dx = x - pl.x, dy = y - pl.y - 1.0f, dz = z - pl.z, d = sqrtf(dx * dx + dy * dy + dz * dz);
    float range = id == SN_BOOM ? 48.0f : 22.0f;
    if (d > range) return;
    float pan = d > 0.5f ? (dx * cosf(yaw) - dz * sinf(yaw)) / d : 0;
    snd_pan(id, vol * (1.0f - d / range), pitch, pan * 0.7f);
}
static void add_fire(int x, int y, int z) { if (inb(x, y, z) && gb(x, y, z) == AIR) set_fire(x, y, z); }
static void prime_tnt(int x, int y, int z, float fuse) {
    sb(x, y, z, AIR);
    snd_at(SN_FUSE, x + .5f, y + .5f, z + .5f, 0.8f, 1.0f);
    for (int i = 0; i < MAXPTNT; i++) if (!ptnts[i].on) {
        PTnt *p = &ptnts[i];
        memset(p, 0, sizeof(*p));
        p->on = 1; p->e.x = x + .5f; p->e.y = (float)y; p->e.z = z + .5f;
        p->e.vy = 3; p->e.vx = (rndf() - .5f) * 2; p->e.vz = (rndf() - .5f) * 2; p->fuse = fuse;
        return;
    }
}
static void spawn_particles(int x, int y, int z, u8 b) {
    if (!is_block(b)) return;
    for (int n = 0; n < 7; n++) for (int i = 0; i < MAXPART; i++) if (!parts[i].on) {
        Part *p = &parts[i];
        p->on = 1; p->id = b; p->life = .5f + rndf() * .5f;
        p->x = x + .2f + rndf() * .6f; p->y = y + .2f + rndf() * .6f; p->z = z + .2f + rndf() * .6f;
        p->vx = (rndf() - .5f) * 4; p->vy = rndf() * 4 + 1; p->vz = (rndf() - .5f) * 4;
        break;
    }
}
static void explode(int cx, int cy, int cz, int r, int depth) {
    snd_at(SN_BOOM, cx + .5f, cy + .5f, cz + .5f, 1.0f, 0.85f + rndf() * 0.3f);
    for (int dz = -r; dz <= r; dz++) for (int dy = -r; dy <= r; dy++) for (int dx = -r; dx <= r; dx++) {
        if (dx * dx + dy * dy + dz * dz > r * r + 1) continue;
        int x = cx + dx, y = cy + dy, z = cz + dz;
        u8 b = gb(x, y, z);
        if (b == AIR || unbreakable(b) || !inb(x, y, z)) continue;
        sb(x, y, z, AIR);
        if (b == TNT) prime_tnt(x, y, z, 0.3f + rndf() * 0.9f);
        else if (mode == 1 && (rnd() & 7) == 0 && !is_water(b) && b != FIRE && !is_bed(b) && !is_plant(b) && !is_door(b))
            spawn_item(drop_of(b), x + .5f, y + .5f, z + .5f, rndf() * 4 - 2, 4, rndf() * 4 - 2, 0.5f);
    }
    float px = pl.x - cx - .5f, py = pl.y + 1 - cy - .5f, pz = pl.z - cz - .5f;
    float d = sqrtf(px * px + py * py + pz * pz);
    if (d < 7 && d > 0.01f) { hurt((1 - d / 7) * 14); pl.vx += px / d * 12; pl.vy += 6; pl.vz += pz / d * 12; }
    for (int i = 0; i < MAXMOB; i++) if (mobs[i].alive) {
        float mx = mobs[i].e.x - cx, my = mobs[i].e.y - cy, mz = mobs[i].e.z - cz;
        if (mx * mx + my * my + mz * mz < 49) mobs[i].alive = 0;
    }
    boss_blast(cx, cy, cz);
    if (cur_dim == 3 && dev.on && !dev.dead && dev.rise >= 1.0f) /* TNT Kara Seytan'in elini de hasarlar */
        for (int h = 0; h < 2; h++) {
            float ex = dev.h[h][0] - cx, ey = dev.h[h][1] - cy, ez = dev.h[h][2] - cz;
            if (ex * ex + ey * ey + ez * ez < 14.0f * 14.0f) devil_hit(h, 14.0f);
        }
    if (cur_dim == 3 && dev.on && !dev.dead && (dev.hs == HS_FLY || dev.hs == HS_STUN)) {
        float ex = dev.hx - cx, ey = dev.hy - cy, ez = dev.hz - cz;
        if (ex * ex + ey * ey + ez * ez < 20.0f * 20.0f) devil_hit(2, 14.0f);
    }
}

/* ---------------- yapilar: sandik ganimetleri, magara kapisi, kirik portal ---------------- */
typedef struct { u8 id, lo, hi, w; } Loot;
static const Loot LOOT_C[] = {{STICK,2,6,10},{PLANKS,4,12,10},{SEEDS,2,6,9},{CARROTI,1,4,7},{BREAD,1,3,8},{APPLE,1,3,8},{COAL,2,6,10},{FLINT,1,3,5},{WOOL,1,3,4}};
static const Loot LOOT_M[] = {{INGOT_I,1,4,10},{POWDER,1,4,6},{INGOT_G,1,3,5},{GLOW,2,6,5},{BUCKET,1,1,3},{HOE,1,1,2},{SHEARS,1,1,2},{TNT,1,3,2}};
static const Loot LOOT_R[] = {{DIAMOND,1,2,10},{TOOL0+2,1,1,5},{TOOL0+14,1,1,4},{GOLDB,1,1,3},{OBSID,1,3,3}};
static void loot_put(Chest *c, u8 id, int n) {
    int s = rnd() % 27;
    for (int k = 0; k < 27; k++, s = (s + 7) % 27)
        if (!c->s[s].id) { c->s[s].id = id; c->s[s].n = n; c->s[s].d = 0; return; }
}
static void loot_roll(Chest *c, const Loot *t, int cnt, int rolls) {
    int total = 0;
    for (int i = 0; i < cnt; i++) total += t[i].w;
    while (rolls-- > 0) {
        int q = rnd() % total, i = 0;
        while (q >= t[i].w) q -= t[i++].w;
        loot_put(c, t[i].id, t[i].lo + rnd() % (t[i].hi - t[i].lo + 1));
    }
}
#define NL(t) ((int)(sizeof(t) / sizeof(t[0])))
static void wset(int x, int y, int z, u8 b) { if (inb(x, y, z)) world[IDX(x, y, z)] = b; }
/* tur: 0 magara, 1 baslangic kampi, 2 kirik portal */
static void gen_chest(int x, int y, int z, int kind) {
    Chest *c = chest_new(x, y, z);
    if (!c) return;
    wset(x, y, z, CHEST + (kind == 2 ? 2 : (kind == 1 ? 3 : rnd() % 4)));
    if (kind == 0) {
        loot_roll(c, LOOT_C, NL(LOOT_C), 3 + rnd() % 2);
        loot_roll(c, LOOT_M, NL(LOOT_M), 1 + rnd() % 2);
        if (rnd() % 100 < 35) loot_roll(c, LOOT_R, NL(LOOT_R), 1);
    } else if (kind == 1) {
        loot_put(c, BREAD, 4); loot_put(c, SEEDS, 8); loot_put(c, CARROTI, 4); loot_put(c, BUCKET, 1);
        loot_put(c, HOE, 1); loot_put(c, PLANKS, 16);
        loot_roll(c, LOOT_C, NL(LOOT_C), 2);
    } else {
        loot_put(c, DIAMOND, 1); loot_put(c, INGOT_G, 4 + rnd() % 4); loot_put(c, OBSID, 3 + rnd() % 3);
        loot_put(c, FSTEEL, 1);
        loot_roll(c, LOOT_M, NL(LOOT_M), 2); loot_roll(c, LOOT_R, NL(LOOT_R), 1);
    }
}
static int veg(u8 b) { return b == LOG || b == LEAVES || b == CACTUS || is_plant(b); }
static void clear_veg(int cx, int cz, int rx, int rz, int y0) {
    for (int z = cz - rz; z <= cz + rz; z++)
        for (int x = cx - rx; x <= cx + rx; x++)
            for (int y = y0; y < WY; y++)
                if (inb(x, y, z) && veg(world[IDX(x, y, z)])) world[IDX(x, y, z)] = AIR;
}
/* alttaki bosluklari doldurur (yapi havada kalmasin) */
static void fill_down(int x, int y, int z, u8 b) {
    for (; y > 0 && inb(x, y, z) && !solid_b(world[IDX(x, y, z)]); y--) world[IDX(x, y, z)] = b;
}
/* dogma noktasina yakin, duz ve kuru bir yer arar */
static void find_site(int mind, int maxd, int r, int lox, int hix, int loz, int hiz, int avx, int avz, int avr, int *ox, int *oy, int *oz) {
    int best = 1 << 30;
    *ox = lox; *oz = loz; *oy = SEA + 2;
    for (int t = 0; t < 700; t++) {
        float a = rndf() * 2 * PI, d = mind + rndf() * (maxd - mind) + (t > 500 ? 20 : 0);
        int x = (int)(wspawnx + cosf(a) * d), z = (int)(wspawnz + sinf(a) * d);
        if (x < lox || x > hix || z < loz || z > hiz) continue;
        if (avr && (x - avx) * (x - avx) + (z - avz) * (z - avz) < avr * avr) continue;
        float dsx = x - wspawnx, dsz = z - wspawnz;
        if (dsx * dsx + dsz * dsz < mind * mind * 0.8f) continue;
        int sum = 0, cnt = 0, water = 0;
        for (int dz = -r; dz <= r; dz += 2)
            for (int dx = -r; dx <= r; dx += 2) { int h = hmap[x + dx + WX * (z + dz)]; sum += h; cnt++; if (h <= SEA) water++; }
        int avg = sum / cnt, dev = 0;
        for (int dz = -r; dz <= r; dz += 2)
            for (int dx = -r; dx <= r; dx += 2) dev += abs(hmap[x + dx + WX * (z + dz)] - avg);
        int score = water * 40 + dev;
        if (score < best) { best = score; *ox = x; *oz = z; *oy = avg + 1; }
    }
}
/* ---- dunya kenari dag seti + magara yerlesimi ----
 * Dunyanin dort kenarinda RIM_W blok genisliginde dag duvari yukselir. Magara kapisi zorunlu olarak
 * kuzey kenardaki bu dagin onunde durur (kapi guneye bakar, dag kapinin arkasinda yukselir):
 *   CAVE_PLACE 1: kuzey kenarin tam ortasi,  2: kuzey bati ya da kuzey dogu kose,  0: rastgele secim */
#define CAVE_PLACE 0
#define CAVE_EDGE_Z 11
/* (x,z) sutununun dag duvariyla yukselmis yuksekligi; kapinin onundeki koridor bos birakilir */
static int rim_height(int x, int z, int h) {
    int e = z; /* dag yalnizca kapinin bulundugu kuzey kenarda yukselir */
    if (e >= RIM_W) return h;
    float t = 1.0f - (float)e / RIM_W, s = t * t * (3 - 2 * t);
    if (cave.on && z >= cave.z + 1) { /* kapinin onu acik kalir, yanlarda dag baslar; koridor uzakta yumusakca soner */
        float side = clampf((abs(x - cave.x) - 5) / 7.0f, 0, 1);
        float fade = clampf((cave.z + 40 - z) / 16.0f, 0, 1);
        s *= 1.0f - (1.0f - side) * fade;
    }
    float hp = 44 + fbm2(x * 0.06f + 300, z * 0.06f + 300) * 14;
    int top = h + (int)(fmaxf(0, hp - h) * s + 0.5f);
    return top > WY - 4 ? WY - 4 : top;
}
/* kapinin onundeki alani kapi seviyesine esitler; cevreye yumusak gecis */
static void grade_plaza(void) {
    int sy = cave.y - 1; /* yuzey blogu */
    for (int z = cave.z + 1; z <= cave.z + 30; z++)
        for (int x = cave.x - 18; x <= cave.x + 18; x++) {
            if (x < 1 || x >= WX - 1 || z >= WZ - 1) continue;
            int ds = abs(x - cave.x) - 7;
            if (z - cave.z - 14 > ds) ds = z - cave.z - 14;
            if (ds < 0) ds = 0;
            float b = clampf(ds / 10.0f, 0, 1);
            b = b * b * (3 - 2 * b);
            int h = hmap[x + WX * z], hn = (int)(sy * (1 - b) + h * b + 0.5f);
            for (int y = (hn < h ? hn : h) + 1; y < WY; y++)
                if (veg(world[IDX(x, y, z)])) world[IDX(x, y, z)] = AIR;
            if (hn == h) continue;
            if (hn > h) for (int y = h; y < hn; y++) world[IDX(x, y, z)] = DIRT;
            else for (int y = hn + 1; y <= h; y++) world[IDX(x, y, z)] = AIR;
            world[IDX(x, hn, z)] = hn > SEA + 1 ? GRASS : SAND;
            hmap[x + WX * z] = hn;
        }
}
/* ---- bagimsiz tepeler: dunyanin her yerine degil, sayili yerlere (kiyi yarimadalari dahil) ---- */
#define MAXPEAK 6
static short pk_x[MAXPEAK], pk_z[MAXPEAK], pk_r[MAXPEAK], pk_t[MAXPEAK];
static int npk;
static int water_pct(int x, int z, int r) {
    int w = 0, c = 0;
    for (int dz = -r; dz <= r; dz += 2)
        for (int dx = -r; dx <= r; dx += 2) {
            int xx = x + dx, zz = z + dz;
            if (xx < 0 || zz < 0 || xx >= WX || zz >= WZ) continue;
            c++; if (hmap[xx + WX * zz] <= SEA) w++;
        }
    return c ? w * 100 / c : 100;
}
static void pick_peaks(void) {
    int want_island = 1, want_land = 1;
    npk = 0;
    for (int t = 0; t < 2000 && npk < MAXPEAK && (want_island > 0 || want_land > 0); t++) {
        int r = 7 + rnd() % 5, x = 16 + rnd() % (WX - 32), z = 16 + rnd() % (WZ - 32);
        if (hmap[x + WX * z] <= SEA + 1 || lay_zone[x + WX * z] >= 2) continue;
        float sx = x - wspawnx, sz = z - wspawnz;
        if (sx * sx + sz * sz < 26 * 26) continue;
        if (cave.on && (x - cave.x) * (x - cave.x) + (z - cave.z) * (z - cave.z) < 30 * 30) continue;
        int ok = 1;
        for (int i = 0; i < npk; i++) { int ddx = x - pk_x[i], ddz = z - pk_z[i]; if (ddx * ddx + ddz * ddz < 28 * 28) ok = 0; }
        if (!ok) continue;
        int wp = water_pct(x, z, r + 4), island = wp >= 30 && wp <= 85;
        if (island) { if (want_island <= 0) continue; }
        else if (wp > 10 || want_land <= 0) continue;
        if (island) want_island--; else want_land--;
        pk_x[npk] = x; pk_z[npk] = z; pk_r[npk] = r; pk_t[npk] = 38 + rnd() % 14; npk++;
    }
}
static void raise_peaks(void) {
    for (int p = 0; p < npk; p++)
        for (int z = pk_z[p] - pk_r[p]; z <= pk_z[p] + pk_r[p]; z++)
            for (int x = pk_x[p] - pk_r[p]; x <= pk_x[p] + pk_r[p]; x++) {
                if (x < 1 || z < 1 || x >= WX - 1 || z >= WZ - 1) continue;
                float dx = x - pk_x[p], dz = z - pk_z[p], d = sqrtf(dx * dx + dz * dz);
                int h = hmap[x + WX * z];
                if (d >= pk_r[p] || h <= SEA) continue;
                float t = 1.0f - d / pk_r[p], sm = t * t * (3 - 2 * t);
                float tp = pk_t[p] + (fbm2(x * 0.12f + 40, z * 0.12f + 40) - 0.5f) * 5;
                int top = h + (int)(fmaxf(0, tp - h) * sm + 0.5f);
                if (top <= h) continue;
                if (top > WY - 4) top = WY - 4;
                for (int y = h + 1; y < WY; y++) if (veg(world[IDX(x, y, z)])) world[IDX(x, y, z)] = AIR;
                for (int y = h; y <= top; y++) {
                    u8 b = STONE;
                    if (y == top) b = top > 44 ? SNOW : (top > 36 ? STONE : GRASS);
                    else if (y >= top - 2 && top <= 36) b = DIRT;
                    world[IDX(x, y, z)] = b;
                }
                hmap[x + WX * z] = top;
            }
}
static void raise_rim(void) {
    for (int z = 0; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            int h = hmap[x + WX * z], top = rim_height(x, z, h);
            if (top <= h) continue;
            for (int y = h + 1; y < WY; y++)
                if (veg(world[IDX(x, y, z)])) world[IDX(x, y, z)] = AIR;
            int near_cave = abs(x - cave.x) <= 12 && z <= cave.z + 1; /* kapi yamaciyla ayni kaya */
            for (int y = h; y <= top; y++) {
                u8 b = STONE;
                if (near_cave) b = vn3(x * 0.37f, y * 0.45f, z * 0.37f) > 0.66f ? DARKROCK : ROCK;
                else if (y == top && top > 44) b = SNOW;
                world[IDX(x, y, z)] = b;
            }
            hmap[x + WX * z] = top;
        }
}
/* magara kapisi: kuzey kenar dagin onunde, tam ortada ya da koseye yakin */
static void pick_cave_site(void) {
    int place = CAVE_PLACE;
    if (!place) place = 1 + (int)(rnd() & 1);
    cave.z = CAVE_EDGE_Z;
    cave.x = place == 1 ? WX / 2 : ((rnd() & 1) ? 14 : WX - 15);
    int sum = 0, cnt = 0;
    for (int z = cave.z + 2; z <= cave.z + 14; z += 2)
        for (int x = cave.x - 6; x <= cave.x + 6; x += 2) { sum += hmap[x + WX * z]; cnt++; }
    cave.y = sum / cnt + 1;
    if (cave.y < SEA + 3) cave.y = SEA + 3;
    if (cave.y > SEA + 9) cave.y = SEA + 9;
    cave.on = 1;
}
/* cizimdeki magara girisi: kaya yamaci, koyu tas cerceve, muhurlu kapi, arkasinda kara portal.
 * Kapi guneye (+z) bakar; onu yosunlu zemin, sunak tasi kapidan uc blok ileride. */
static void build_cave(int ax, int ay, int az, int dark) {
    for (int dz = -8; dz <= 11; dz++)
        for (int dx = -10; dx <= 10; dx++) {
            int x = ax + dx, z = az + dz;
            for (int y = ay; y < WY; y++)
                if (inb(x, y, z) && (veg(world[IDX(x, y, z)]) || is_water(world[IDX(x, y, z)]))) world[IDX(x, y, z)] = AIR;
            if (dz >= 1 && dz <= 8 && abs(dx) <= 6) { /* duz giris alani */
                for (int y = ay; y < ay + 14; y++) wset(x, y, z, AIR);
                wset(x, ay - 1, z, MOSS);
                fill_down(x, ay - 2, z, DIRT);
            } else if (dz > 8 && abs(dx) <= 3) { /* yaklasma yolu: yuksek araziyi basamakla ac */
                for (int y = ay + dz - 8; y < ay + 14; y++) wset(x, y, z, AIR);
                fill_down(x, ay - 1, z, DIRT);
            }
        }
    for (int dz = -7; dz <= 0; dz++)
        for (int dx = -9; dx <= 9; dx++) {
            int h = 11 - (dx * dx) / 9 - (-dz > 3 ? (-dz - 3) * 2 : 0) + (int)(hsh(ax + dx, 77, az + dz) % 3) - 1;
            if (h < 1) continue;
            for (int y = ay - 1; y < ay - 1 + h; y++)
                wset(ax + dx, y, az + dz, vn3((ax + dx) * 0.37f, y * 0.45f, (az + dz) * 0.37f) > 0.66f ? DARKROCK : ROCK);
            fill_down(ax + dx, ay - 2, az + dz, STONE);
        }
    for (int dz = -4; dz <= 0; dz++)
        for (int y = -1; y <= 5; y++)
            for (int dx = -2; dx <= 2; dx++) {
                int inner = abs(dx) <= 1 && y >= 0 && y <= 4;
                u8 b = FRAME;
                if (inner && dz >= -2 && dz <= -1) b = AIR;
                if (inner && dz == -3) b = PORTAL;
                if (inner && dz == 0) b = dark ? AIR : SEAL;
                wset(ax + dx, ay + y, az + dz, b);
            }
    if (!dark) wset(ax, ay, az + 3, ALTAR);
    static const signed char BL[6][3] = {{-5,0,1}, {-4,0,1}, {-5,1,1}, {-6,0,1}, {-5,0,2}, {-6,1,1}};
    for (int i = 0; i < 6; i++) wset(ax + BL[i][0], ay + BL[i][1], az + BL[i][2], DARKROCK);
}
static void build_ruin(int ax, int ay, int az) {
    clear_veg(ax, az, 8, 7, ay);
    for (int dz = -4; dz <= 4; dz++)
        for (int dx = -5; dx <= 5; dx++) {
            int x = ax + dx, z = az + dz;
            float d = sqrtf(dx * dx * 0.7f + dz * dz * 1.2f);
            if (d > 4.6f) continue;
            for (int y = ay; y < ay + 8; y++) wset(x, y, z, AIR);
            int nether = (abs(dx) <= 2 && abs(dz) <= 1) || (int)(hsh(x, 31, z) % 100) < (int)(105 - d * 24);
            wset(x, ay - 1, z, nether ? NETHER : GRASS);
            fill_down(x, ay - 2, z, DIRT);
        }
    for (int h = 0; h <= 4; h++) /* 4x5 cerceve, bir kosesi yikik */
        for (int dx = -1; dx <= 2; dx++) {
            if (!(dx == -1 || dx == 2 || h == 0 || h == 4)) continue;
            if ((dx >= 1 && h == 4) || (dx == 2 && h == 3) || (dx == -1 && h == 2)) continue;
            wset(ax + dx, ay + h, az, (hsh(ax + dx, h, az) % 4 == 0 || (dx == -1 && h == 3)) ? CRYOBS : OBSID);
        }
    wset(ax + 3, ay, az + 1, OBSID); wset(ax + 3, ay, az + 2, CRYOBS); wset(ax + 1, ay, az - 2, OBSID);
    wset(ax - 3, ay, az - 1, NETHER); wset(ax - 3, ay + 1, az - 1, GOLDB);
    wset(ax + 2, ay - 1, az + 2, MAGMA); wset(ax - 2, ay - 1, az - 2, MAGMA); wset(ax + 4, ay - 1, az - 1, MAGMA);
    gen_chest(ax - 2, ay, az + 2, 2);
}
/* ---- KARA SHEERHA arenasi: karanlik dunyada duz, daire seklinde alan; kenarda 8 sutun ---- */
static void boss_pillar_pos(int k, int *px, int *pz) {
    float a = k * (2 * PI / 8) + PI / 8;
    *px = boss.cx + (int)floorf(cosf(a) * 15.5f + 0.5f);
    *pz = boss.cz + (int)floorf(sinf(a) * 15.5f + 0.5f);
}
static void boss_pillars_raw(u8 *w, int on) { /* sutun tepeleri: yanarsa arena aydinlanir */
    for (int k = 0; k < 8; k++) {
        int px, pz; boss_pillar_pos(k, &px, &pz);
        if (inb(px, boss.cy + 4, pz)) w[IDX(px, boss.cy + 4, pz)] = on ? GLOW : DARKROCK;
    }
}
static void boss_pillars_sb(int on) { /* oyun icinde (karanlik dunyadayken) */
    if (cur_dim != 1) return;
    for (int k = 0; k < 8; k++) {
        int px, pz; boss_pillar_pos(k, &px, &pz);
        if (gb(px, boss.cy + 4, pz) == GLOW || gb(px, boss.cy + 4, pz) == DARKROCK) sb(px, boss.cy + 4, pz, on ? GLOW : DARKROCK);
    }
}
static void boss_setup(void) { /* kapinin konumuna gore arena yeri; boss sifirlanir */
    memset(&boss, 0, sizeof(boss));
    boss.on = cave.on;
    boss.cx = (int)clampf((float)cave.x, 26, WX - 27);
    boss.cz = cave.z + 62; if (boss.cz > WZ - 36) boss.cz = WZ - 36;
    boss.cy = cave.y;
    boss.x = boss.cx + .5f; boss.z = boss.cz + .5f; boss.y = (float)boss.cy; boss.yaw = PI; boss.hp = BOSS_HP;
}
static void boss_build_arena(u8 *w) {
    int cx = boss.cx, cz = boss.cz, fy = boss.cy - 1, ext = ARENA_R + 12;
    for (int z = cz - ext; z <= cz + ext; z++)
        for (int x = cx - ext; x <= cx + ext; x++) {
            if (x < 1 || z < 1 || x >= WX - 1 || z >= WZ - 1) continue;
            float dx = (float)(x - cx), dz = (float)(z - cz), d = sqrtf(dx * dx + dz * dz);
            if (d > ext) continue;
            int ht = 0;
            for (int y = WY - 1; y > 0; y--) if (w[IDX(x, y, z)] != AIR) { ht = y; break; }
            float b = clampf((d - (ARENA_R + 2)) / 10.0f, 0, 1); b = b * b * (3 - 2 * b);
            int hn = (int)(fy * (1 - b) + ht * b + 0.5f);
            if (hn < 2) hn = 2;
            if (hn > WY - 20) hn = WY - 20;
            if (hn > ht) { for (int y = ht + 1; y <= hn; y++) w[IDX(x, y, z)] = STONE; }
            else for (int y = hn + 1; y <= ht; y++) w[IDX(x, y, z)] = AIR;
            if (d <= ARENA_R + 2) for (int y = hn + 1; y <= hn + 14 && y < WY; y++) w[IDX(x, y, z)] = AIR;
            u8 top = STONE;
            if (d <= ARENA_R) {
                top = (hsh(x, 3, z) % 9 == 0) ? STONE : DARKROCK;
                if (d > ARENA_R - 1.2f || fabsf(d - 8.0f) < 0.6f) top = OBSID; /* dis halka ve ic halka */
            }
            w[IDX(x, hn, z)] = top;
        }
    w[IDX(cx, fy, cz)] = FRAME; /* isaret blogu: FRAME = boss yasiyor, BEDROCK = yenildi */
    for (int k = 0; k < 8; k++) {
        int px, pz; boss_pillar_pos(k, &px, &pz);
        for (int y = boss.cy; y <= boss.cy + 4; y++) if (inb(px, y, pz)) w[IDX(px, y, pz)] = DARKROCK;
    }
}
static void boss_state_reset(void) { /* oyuncu boyuttan ayrilir ya da olurse boss yeniden uyur, cani dolar */
    if (!boss.on || boss.dead) return;
    boss.state = BS_SLEEP; boss.atk = BA_NONE; boss.phase2 = 0; boss.hp = BOSS_HP;
    boss.x = boss.cx + .5f; boss.z = boss.cz + .5f; boss.y = (float)boss.cy; boss.yaw = PI;
    boss.rise = boss.rear = boss.alert = boss.heard = boss.cool = boss.t = boss.at = 0;
    boss.light = boss.shk = boss.shake = boss.hurt = boss.vuln = boss.openM = 0;
    boss.beamOn = 0; boss.moved = 0; boss.sleepy = 0;
    boss_pillars_raw(worlds[1], 0);
}
static void boss_dim_change(void) { boss_state_reset(); }
static void boss_load_check(void) { /* kayit yuklenince: arena yoksa (eski kayit) kur; yenildi mi bak */
    boss_setup();
    if (void_done) { boss.on = 0; return; } /* karanlik dunya yikildi: yerinde VOID var */
    if (!boss.on) return;
    u8 m = worlds[1][IDX(boss.cx, boss.cy - 1, boss.cz)];
    if (m != FRAME && m != BEDROCK) { boss_build_arena(worlds[1]); m = FRAME; }
    boss.dead = (m == BEDROCK);
    boss_pillars_raw(worlds[1], boss.dead);
}
static void gen_dark(void) {
    world = worlds[1];
    memset(world, 0, NW);
    for (int z = 0; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            float dx = (float)(x - cave.x), dz = (float)(z - cave.z), d = sqrtf(dx * dx + dz * dz);
            float k = clampf((d - 15) / 12.0f, 0, 1);
            int h = (int)(cave.y - 1 + (fbm2(x * 0.035f + 500, z * 0.035f + 500) - 0.5f) * 20 * k + 0.5f);
            h = rim_height(x, z, h); /* karanlik dunyada da kenarlarda dag */
            if (h < 3) h = 3;
            if (h > WY - 12) h = WY - 12;
            for (int y = 0; y <= h; y++) world[IDX(x, y, z)] = y == 0 ? BEDROCK : STONE;
            if (d > 16 && rnd() % 170 == 0)
                for (int y = h + 1, top = h + 2 + rnd() % 6; y <= top; y++) world[IDX(x, y, z)] = DARKROCK;
        }
    build_cave(cave.x, cave.y, cave.z, 1);
    boss_setup(); boss_build_arena(worlds[1]); /* KARA SHEERHA arenasi */
    world = worlds[0];
}
/* ---- Zigher boyutu: kirmizi, acik tavanli netherrack diyari; ortada donus portali ---- */
#define ZIG_X (WX / 2)
#define ZIG_Z (WZ / 2)
#define ZIG_Y 24    /* portalin onunde durulan seviye */
#define ZIG_LAVA 16 /* magma golu seviyesi */
static void gen_zigher(void) {
    world = worlds[2];
    memset(world, 0, NW);
    for (int z = 0; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            float dx = (float)(x - ZIG_X), dz = (float)(z - ZIG_Z), d = sqrtf(dx * dx + dz * dz);
            float n = fbm2(x * 0.03f + 700, z * 0.03f + 700), r2 = fbm2(x * 0.09f + 60, z * 0.09f + 60);
            int h = (int)(ZIG_Y - 4 + (n - 0.5f) * 30 + (r2 - 0.5f) * 6 + 0.5f);
            float k = clampf((d - 9) / 12.0f, 0, 1);
            h = (int)((ZIG_Y - 1) * (1 - k) + h * k + 0.5f);
            if (h < 5) h = 5;
            if (h > WY - 14) h = WY - 14;
            for (int y = 0; y <= h; y++) world[IDX(x, y, z)] = y == 0 ? BEDROCK : NETHER;
            if (d > 10) {
                u32 q = hsh(x, h, z) % 100;
                if (vn3(x * 0.11f, h * 0.2f, z * 0.11f) > 0.68f) world[IDX(x, h, z)] = DARKROCK;
                else if (q == 0) world[IDX(x, h, z)] = GOLDB;
                else if (q < 3) world[IDX(x, h, z)] = MAGMA;
            }
            for (int y = h + 1; y <= ZIG_LAVA; y++) world[IDX(x, y, z)] = MAGMA; /* magma golleri */
            if (d > 14 && h > ZIG_LAVA) {
                if (rnd() % 210 == 0) { /* obsidyen sivri kayalar */
                    for (int y = h + 1, top = h + 3 + rnd() % 6; y <= top && y < WY - 2; y++) world[IDX(x, y, z)] = OBSID;
                } else if (rnd() % 150 == 0) { /* parlaktas kumeleri */
                    world[IDX(x, h + 1, z)] = GLOW;
                    if (rnd() & 1) world[IDX(x, h + 2, z)] = GLOW;
                }
            }
        }
    /* donus portali: 4x5 obsidyen cerceve, alt sirasi zemine gomulu (icerisi yuruyerek girilir) */
    for (int h = -1; h <= 3; h++)
        for (int dx = -1; dx <= 2; dx++) {
            int edge = (dx == -1 || dx == 2 || h == -1 || h == 3);
            wset(ZIG_X + dx, ZIG_Y + h, ZIG_Z, edge ? ((hsh(ZIG_X + dx, h, ZIG_Z) % 5 == 0) ? CRYOBS : OBSID) : ZPORTAL);
        }
    wset(ZIG_X - 2, ZIG_Y, ZIG_Z + 1, GLOW); wset(ZIG_X + 3, ZIG_Y, ZIG_Z + 1, GLOW);
    wset(ZIG_X - 2, ZIG_Y - 1, ZIG_Z + 1, MAGMA); wset(ZIG_X + 3, ZIG_Y - 1, ZIG_Z + 1, MAGMA);
    world = worlds[0];
}

/* ---- VOID boyutu: bos uzayda yuzen, parca parca adalar (karanlik dunyanin bellegini kullanir) ---- */
static void void_island(int cx, int cy, int cz, int rad, int depth, int big) {
    u32 sd = hsh(cx, cy, cz);
    float ox = (float)(sd & 255), oz = (float)((sd >> 8) & 255);
    int ext = rad + 5;
    for (int dz = -ext; dz <= ext; dz++)
        for (int dx = -ext; dx <= ext; dx++) {
            int x = cx + dx, z = cz + dz;
            if (x < 1 || z < 1 || x >= WX - 1 || z >= WZ - 1) continue;
            float d = sqrtf((float)(dx * dx + dz * dz));
            float r = rad * (0.72f + 0.55f * fbm2(x * 0.17f + ox, z * 0.17f + oz)); /* duzensiz kenar */
            if (d > r) continue;
            float t = d / r;
            int th = (int)(depth * (1.0f - t * t) * (0.65f + 0.7f * fbm2(x * 0.23f + oz, z * 0.23f + ox)) + 0.5f); /* alta dogru sivrilir */
            if (th < 1) th = 1;
            for (int y = cy - th; y <= cy; y++) {
                if (y < 1 || y >= WY - 2) continue;
                u8 b = STONE;
                if (y == cy) b = DARKROCK;
                else if (y < cy - th / 2 && hsh(x, y, z) % 7 == 0) b = OBSID;
                else if (y < cy - 1 && hsh(x, y, z) % 53 == 0) b = CRYOBS;
                world[IDX(x, y, z)] = b;
            }
            if (big && d > 4.0f && cy + 3 < WY - 2 && rnd() % 46 == 0) { /* yol gosteren parlak kristaller */
                world[IDX(x, cy + 1, z)] = GLOW;
                if (rnd() & 1) world[IDX(x, cy + 2, z)] = GLOW;
            }
        }
}
static void gen_void(void) {
    u8 *keep = world;
    world = worlds[1];
    memset(world, 0, NW);
    int ix[48], iy[48], iz[48], ir[48], n = 0;
    void_island(VOID_X, VOID_Y, VOID_Z, 15, 15, 1); /* ortada buyuk ada: dusunce buraya ineriz */
    ix[0] = VOID_X; iy[0] = VOID_Y; iz[0] = VOID_Z; ir[0] = 15; n = 1;
    for (int tries = 0; tries < 900 && n < 34; tries++) {
        int r = 3 + (int)(rnd() % 8);
        int x = 14 + r + (int)(rnd() % (WX - 28 - 2 * r)), z = 14 + r + (int)(rnd() % (WZ - 28 - 2 * r)), y = 16 + (int)(rnd() % 34);
        int ok = 1;
        for (int i = 0; i < n && ok; i++) {
            float dx = (float)(x - ix[i]), dy = (float)(y - iy[i]), dz = (float)(z - iz[i]), m = (float)(ir[i] + r + 8);
            if (dx * dx + dy * dy + dz * dz < m * m) ok = 0;
        }
        if (!ok) continue;
        ix[n] = x; iy[n] = y; iz[n] = z; ir[n] = r; n++;
        void_island(x, y, z, r, 4 + r, 1);
    }
    for (int i = 0; i < 110; i++) { /* parca parca kucuk kayalar */
        int x = 8 + (int)(rnd() % (WX - 16)), z = 8 + (int)(rnd() % (WZ - 16)), y = 8 + (int)(rnd() % 46);
        float dx = (float)(x - VOID_X), dz = (float)(z - VOID_Z);
        if (dx * dx + dz * dz < 24 * 24 && y > VOID_Y - 18) continue; /* orta adanin ustunu ve yanini acik birak */
        void_island(x, y, z, 1 + (int)(rnd() % 2), 2 + (int)(rnd() % 3), 0);
    }
    world = keep;
}
static void gen_structures(void) {
    memset(chests, 0, sizeof(chests));
    memset(&cave, 0, sizeof(cave)); memset(&ruin, 0, sizeof(ruin));
    pick_cave_site();   /* kuzey kenar: tam orta ya da kose */
    grade_plaza();      /* kapinin onu duz */
    raise_rim();        /* yalnizca kuzey (kapi) kenarinda dag */
    pick_peaks(); raise_peaks(); /* birkac bagimsiz tepe, adalarda da */
    build_cave(cave.x, cave.y, cave.z, 0);
    find_site(16, 34, 6, 10, WX - 11, 10, WZ - 11, cave.x, cave.z, 22, &ruin.x, &ruin.y, &ruin.z);
    if (ruin.y < SEA + 2) ruin.y = SEA + 2;
    if (ruin.y > WY - 14) ruin.y = WY - 14;
    ruin.on = 1;
    build_ruin(ruin.x, ruin.y, ruin.z);
    /* magara sandiklari */
    for (int t = 0, n = 0; t < 40000 && n < 14; t++) {
        int x = 3 + rnd() % (WX - 6), z = 3 + rnd() % (WZ - 6), h = hmap[x + WX * z];
        if (h < 12) continue;
        int y = 4 + rnd() % (h - 10);
        while (y > 3 && world[IDX(x, y - 1, z)] == AIR) y--;
        u8 under = world[IDX(x, y - 1, z)];
        if (world[IDX(x, y, z)] != AIR || world[IDX(x, y + 1, z)] != AIR || !(under == STONE || under == GRAVEL || under == COAL)) continue;
        if (abs(x - cave.x) < 12 && abs(z - cave.z) < 13) continue;
        gen_chest(x, y, z, 0);
        n++;
    }
    gen_dark();
    gen_zigher();
}

/* ---- boyut gecisi ve magara kapisi ---- */
static void set_dim(int d) {
    cur_dim = d; world = worlds[d == 3 ? 1 : d];
    for (int z = 0; z < WZ; z++) for (int x = 0; x < WX; x++) update_top(x, z);
}
static void change_dim(int d) {
    if (d != 3) { memset(&dev, 0, sizeof(dev)); fin.softland = 0; }
    fall_land_all();
    boss_dim_change();
    set_dim(d);
    reset_entities();
    rebuild_all();
    sim_rescan();
}
static int zov_on, zov_x, zov_y, zov_z; /* Zigher'e girilen yeryuzu portal hucresi */
static float zp_t;
static int zp_latch;
static void travel_zigher(void) {
    if (cur_dim == 0) {
        zov_x = (int)floorf(pl.x); zov_y = (int)floorf(pl.y); zov_z = (int)floorf(pl.z); zov_on = 1;
        change_dim(2);
        pl.x = ZIG_X + 1.0f; pl.y = (float)ZIG_Y; pl.z = ZIG_Z + 2.5f;
        yaw = PI;
        say("ZIGHER BOYUTU...");
    } else {
        change_dim(0);
        if (zov_on && inb(zov_x, zov_y, zov_z)) { pl.x = zov_x + .5f; pl.y = (float)zov_y; pl.z = zov_z + .5f; }
        else { pl.x = wspawnx; pl.y = wspawny; pl.z = wspawnz; }
        while (pl.y < WY && box_hit(pl.x, pl.y, pl.z, 0.3f, 1.8f)) pl.y = floorf(pl.y) + 1.0f;
        say("YERYUZUNE DONDUN");
    }
    pl.vx = pl.vy = pl.vz = 0; pitch = 0;
    zp_latch = 1; zp_t = 0; portal_latch = 1; fade_in = 1.0f;
}
static void update_zportal(float dt) {
    if (cur_dim == 1) return;
    int bx = (int)floorf(pl.x), bz = (int)floorf(pl.z);
    int inside = gb(bx, (int)floorf(pl.y + 0.3f), bz) == ZPORTAL || gb(bx, (int)floorf(pl.y + 1.2f), bz) == ZPORTAL;
    if (!inside) { zp_latch = 0; zp_t = fmaxf(0, zp_t - dt * 2); }
    else if (!zp_latch) {
        if (zp_t == 0) snd(SN_PORTAL, 1.0f, 0.8f);
        zp_t += dt;
        if (zp_t >= 1.6f) travel_zigher();
    }
}
static void travel(void) {
    if (!cur_dim && void_done) { say("KARANLIK DUNYA YOK OLDU..."); portal_latch = 1; portal_t = 0; return; }
    change_dim(!cur_dim);
    pl.x = cave.x + 0.5f; pl.y = (float)cave.y; pl.z = cave.z + 2.5f;
    pl.vx = pl.vy = pl.vz = 0; yaw = PI; pitch = 0;
    portal_latch = 1; portal_t = 0; fade_in = 1.0f;
    say(cur_dim ? "KARANLIK DUNYA..." : "YERYUZUNE DONDUN");
}
#define GATE_T 4.5f
static void gate_start(void) {
    if (!cave.on || cave.state) return;
    cave.state = 1; cave.t = 0;
    snd_at(SN_CHEST, cave.x + .5f, cave.y + 1.0f, cave.z + 4.5f, 1.0f, 1.6f);
    snd(SN_RUMBLE, 1.0f, 0.72f); /* ~4 sn */
    say("MUHUR COZULUYOR...");
}
static void gate_open_blocks(void) {
    for (int y = 0; y <= 4; y++) for (int x = -1; x <= 1; x++)
        if (gb(cave.x + x, cave.y + y, cave.z) == SEAL) sb(cave.x + x, cave.y + y, cave.z, AIR);
}
static void update_cave(float dt) {
    fade_in = fmaxf(0, fade_in - dt * 1.3f);
    if (!cave.on) return;
    if (cur_dim == 0) {
        float dx = pl.x - cave.x, dz = pl.z - cave.z - 3;
        if (!told_cave && dx * dx + dz * dz < 90 && fabsf(pl.y - cave.y) < 8) { told_cave = 1; say("GIZEMLI BIR MAGARA KAPISI..."); }
        dx = pl.x - ruin.x; dz = pl.z - ruin.z;
        if (ruin.on && !told_ruin && dx * dx + dz * dz < 90 && fabsf(pl.y - ruin.y) < 8) { told_ruin = 1; say("KIRIK PORTAL: OBSIDYENLE ONAR, ATESLE YAK"); }
    }
    if (cur_dim == 0 && cave.state == 1) {
        float before = cave.t;
        cave.t += dt;
        if (cave.t > 0.9f && (int)(cave.t / 0.22f) != (int)(before / 0.22f))
            spawn_particles(cave.x - 1 + rnd() % 3, cave.y + (rnd() & 1 ? 0 : 4), cave.z + 1, ROCK);
        if (cave.t >= GATE_T) {
            cave.state = 2; gate_open_blocks(); say("KAPI ACILDI!");
            snd_at(SN_DOOR, cave.x + .5f, cave.y + 1.0f, cave.z + 1.0f, 1.0f, 0.5f);
        }
    }
    int open = cur_dim == 1 || (cur_dim == 0 && cave.state == 2);
    int inside = open && pl.x > cave.x - 1 && pl.x < cave.x + 2 && pl.y > cave.y - 1 && pl.y < cave.y + 4.5f &&
                 pl.z < cave.z - 1.4f && pl.z > cave.z - 3.5f;
    if (!inside) { portal_latch = 0; portal_t = fmaxf(0, portal_t - dt * 2); }
    else if (!portal_latch) {
        if (portal_t == 0) snd(SN_PORTAL, 1.0f, 1.0f);
        portal_t += dt;
        if (portal_t >= 1.2f) travel();
    }
}

/* ---- oyuncu ---- */
static void respawn(void) {
    if (cur_dim) change_dim(0);
    float x = wspawnx, y = wspawny, z = wspawnz;
    if (bedSet) {
        if (is_bed(gb(bedX, bedY, bedZ))) { x = bedX + .5f; y = bedY + BED_H; z = bedZ + .5f; }
        else { bedSet = 0; say("YATAGIN YOK OLMUS"); }
    }
    spawnx = x; spawny = y; spawnz = z;
    while (y < WY && box_hit(x, y, z, 0.3f, 1.8f)) y = floorf(y) + 1.0f; /* blok icinde dogma */
    pl.x = x; pl.y = y; pl.z = z; pl.vx = pl.vy = pl.vz = 0;
    hp = 20; airt = 10; state = ST_PLAY; flying = 0;
    food = 20; sat = 5; exh = 0; starveT = 0; eatT = 0;
}
static void set_mode(int m) { mode = m; flying = 0; if (m == 0) { hp = 20; food = 20; sat = 5; exh = 0; } }

static void spawn_mob(int type, float x, float y, float z);
static void new_game(u32 sd) {
    rebuild_all();
    cur_dim = 0; world = worlds[0];
    gen_world(sd);
    reset_entities();
    dayT = 0.2f; yaw = pitch = 0;
    int x = WX / 2, z = WZ / 2;
    while (topy[x + WX * z] < SEA && x < WX - 8) x++;
    wspawnx = x + .5f; wspawnz = z + .5f; wspawny = topy[x + WX * z] + 1;
    gen_structures();
    for (int zz = 0; zz < WZ; zz++) for (int xx = 0; xx < WX; xx++) update_top(xx, zz);
    wspawny = topy[x + WX * z] + 1;
    sim_rescan();
    told_cave = told_ruin = portal_latch = 0; portal_t = fade_in = 0; inv_t = 0;
    zp_t = 0; zp_latch = 0; zov_on = 0;
    memset(&fin, 0, sizeof(fin)); memset(&dev, 0, sizeof(dev)); void_done = 0; void_t = 0;
    bedSet = 0;
    if (mode == 0) starter_kit(); else memset(inv, 0, sizeof(inv));
    respawn();
    /* baslangicin yakinina koyun ve domuz surusu */
    int placed = 0;
    for (int tries = 0; tries < 400 && placed < 8; tries++) {
        int range = tries < 200 ? 18 : 40;
        int px = (int)(wspawnx + rndf() * range * 2 - range), pz = (int)(wspawnz + rndf() * range * 2 - range);
        if (px < 2 || pz < 2 || px >= WX - 2 || pz >= WZ - 2) continue;
        int y = topy[px + WX * pz];
        if (y < SEA || gb(px, y, pz) != GRASS || solid_b(gb(px, y + 1, pz)) || solid_b(gb(px, y + 2, pz))) continue;
        spawn_mob(placed < 5 ? MOB_SHEEP : MOB_PIG, px + .5f, y + 1, pz + .5f);
        placed++;
    }
}

/* ---- kaydet / yukle ---- */
typedef struct { char magic[8]; u32 seed; float t, px, py, pz, yaw, pitch, hp; int mode, hot; Slot inv[36]; } SaveHdr;
typedef struct { u8 id, n; } Slot1;
typedef struct { char magic[8]; u32 seed; float t, px, py, pz, yaw, pitch, hp; int mode, hot; Slot1 inv[36]; } SaveHdr1;
typedef struct { int bedSet, bx, by, bz; float wx, wy, wz; } SaveBed; /* MCPSP03 eki */
typedef struct { int zov_on, zov_x, zov_y, zov_z; } SaveZ; /* MCPSP05 eki: Zigher donus noktasi + 3 dunya */
typedef struct { int dim; Gate cave; Ruin ruin; int told_cave, told_ruin, nchest; } SaveExt; /* MCPSP04 eki + sandiklar + 2 dunya */
static u8 remap_v1(u8 id) { return id < 22 ? id : (id == 22 ? PORK : (id == 23 ? COOKED : (id == 24 ? STICK : TOOL0 + (id - 25)))); }
/* Kayit oyunun kendi klasorune yazilir (PSP Go dahili bellekte de calisir).
 * Eski MiniCraft kayitlari da okunur. */
static const char *SAVE_PATHS[] = {
    "sdmc:/switch/MinerCraft/world.sav" /* PSP kayitlari (MCPSP0x) bu dosyaya kopyalanarak da okunur */
};
#define NSAVE ((int)(sizeof(SAVE_PATHS) / sizeof(SAVE_PATHS[0])))

static int rle_write(FILE *f, const u8 *w) {
    static u8 buf[4096];
    int bn = 0, i = 0, ok = 1;
    while (i < NW && ok) {
        u8 v = w[i]; int run = 1;
        while (i + run < NW && run < 255 && w[i + run] == v) run++;
        buf[bn++] = run; buf[bn++] = v; i += run;
        if (bn >= 4094) { ok = fwrite(buf, 1, bn, f) == (size_t)bn; bn = 0; }
    }
    if (bn && ok) ok = fwrite(buf, 1, bn, f) == (size_t)bn;
    return ok;
}
static int save_world(void) {
    FILE *f = NULL;
    fall_land_all();
    mkdir("sdmc:/switch", 0777);
    mkdir("sdmc:/switch/MinerCraft", 0777);
    f = fopen(SAVE_PATHS[0], "wb");
    if (!f) return 0;
    SaveHdr h; memset(&h, 0, sizeof(h));
    memcpy(h.magic, "MCPSP05", 8);
    h.seed = seed; h.t = dayT; h.px = pl.x; h.py = pl.y; h.pz = pl.z; h.yaw = yaw; h.pitch = pitch;
    h.hp = hp; h.mode = mode; h.hot = hot; memcpy(h.inv, inv, sizeof(inv));
    SaveBed sv = { bedSet, bedX, bedY, bedZ, wspawnx, wspawny, wspawnz };
    SaveExt ex = { cur_dim | (void_done ? 8 : 0), cave, ruin, told_cave, told_ruin, 0 }; /* bit 3: dunya yikildi (VOID var) */
    for (int i = 0; i < MAXCHEST; i++) ex.nchest += chests[i].used != 0;
    int ok = fwrite(&h, sizeof(h), 1, f) == 1 && fwrite(&sv, sizeof(sv), 1, f) == 1 && fwrite(&ex, sizeof(ex), 1, f) == 1;
    for (int i = 0; i < MAXCHEST && ok; i++)
        if (chests[i].used) ok = fwrite(&chests[i], sizeof(Chest), 1, f) == 1;
    if (ok) { SaveZ zs = { zov_on, zov_x, zov_y, zov_z }; ok = fwrite(&zs, sizeof(zs), 1, f) == 1; }
    if (ok) ok = rle_write(f, worlds[0]) && rle_write(f, worlds[1]) && rle_write(f, worlds[2]);
    if (fclose(f) != 0) ok = 0;
    return ok;
}
static int load_world(void) {
    FILE *f = NULL;
    for (int i = 0; i < NSAVE && !f; i++) f = fopen(SAVE_PATHS[i], "rb");
    if (!f) return 0;
    SaveHdr h; memset(&h, 0, sizeof(h));
    char mg[8];
    if (fread(mg, 1, 8, f) != 8) { fclose(f); return 0; }
    fseek(f, 0, SEEK_SET);
    SaveBed sv; memset(&sv, 0, sizeof(sv));
    SaveExt ex; memset(&ex, 0, sizeof(ex));
    static Chest tc[MAXCHEST];
    memset(tc, 0, sizeof(tc));
    SaveZ zs; memset(&zs, 0, sizeof(zs));
    int v5 = !memcmp(mg, "MCPSP05", 8), v4 = v5 || !memcmp(mg, "MCPSP04", 8), v3 = !memcmp(mg, "MCPSP03", 8);
    if (v4 || v3 || !memcmp(mg, "MCPSP02", 8)) {
        if (fread(&h, sizeof(h), 1, f) != 1 || ((v3 || v4) && fread(&sv, sizeof(sv), 1, f) != 1)) { fclose(f); return 0; }
        if (v4) {
            if (fread(&ex, sizeof(ex), 1, f) != 1 || ex.nchest < 0 || ex.nchest > MAXCHEST) { fclose(f); return 0; }
            if (ex.nchest && fread(tc, sizeof(Chest), ex.nchest, f) != (size_t)ex.nchest) { fclose(f); return 0; }
            if (v5 && fread(&zs, sizeof(zs), 1, f) != 1) { fclose(f); return 0; }
        }
    } else if (!memcmp(mg, "MCPSP01", 8)) {
        SaveHdr1 o;
        if (fread(&o, sizeof(o), 1, f) != 1) { fclose(f); return 0; }
        h.seed = o.seed; h.t = o.t; h.px = o.px; h.py = o.py; h.pz = o.pz; h.yaw = o.yaw; h.pitch = o.pitch;
        h.hp = o.hp; h.mode = o.mode; h.hot = o.hot;
        for (int q = 0; q < 36; q++) { h.inv[q].id = remap_v1(o.inv[q].id); h.inv[q].n = o.inv[q].n; }
    } else { fclose(f); return 0; }
    /* bozuk dosya mevcut dunyayi bozmasin diye once gecici bellege acilir */
    rebuild_all();
    int total = v5 ? 3 * NW : (v4 ? 2 * NW : NW);
    u8 *tmp = (u8 *)malloc(total);
    if (!tmp) { fclose(f); return 0; }
    static u8 buf[4096];
    int i = 0, run = -1; size_t r;
    while (i < total && (r = fread(buf, 1, sizeof(buf), f)) > 0)
        for (size_t k = 0; k < r && i < total; k++) {
            if (run < 0) run = buf[k];
            else { int n = run < total - i ? run : total - i; memset(tmp + i, buf[k], n); i += n; run = -1; }
        }
    fclose(f);
    if (i < total) { free(tmp); return 0; }
    memset(worlds[1], 0, NW); memset(worlds[2], 0, NW);
    u8 *dst = &worlds[0][0];
    for (int k = 0; k < total; k++) {
        u8 b = (is_block(tmp[k]) && tmp[k] != FIRE) ? tmp[k] : AIR;
        if (k < NW) dst[k] = b; else if (k < 2 * NW) worlds[1][k - NW] = b; else worlds[2][k - 2 * NW] = b;
    }
    free(tmp);
    if (!v5) gen_zigher(); /* eski kayitlarda Zigher yoktur: yeniden uretilir */
    /* eski kayitlarda magara, portal ve sandik yoktur */
    cave = ex.cave; ruin = ex.ruin; told_cave = ex.told_cave; told_ruin = ex.told_ruin;
    if (cave.x < 10 || cave.x >= WX - 10 || cave.z < 8 || cave.z >= WZ - 8 || cave.y < 2 || cave.y >= WY - 8) cave.on = 0;
    int edim = ex.dim & 7;
    void_done = v5 && (ex.dim & 8) != 0;
    memset(&fin, 0, sizeof(fin)); memset(&dev, 0, sizeof(dev)); void_t = 0;
    cur_dim = (v4 && cave.on && edim == 1 && !void_done) ? 1 : ((v5 && edim == 2) ? 2 : ((v5 && void_done && edim == 3) ? 3 : 0));
    zov_on = v5 && zs.zov_on && inb(zs.zov_x, zs.zov_y, zs.zov_z); zov_x = zs.zov_x; zov_y = zs.zov_y; zov_z = zs.zov_z;
    world = worlds[cur_dim == 3 ? 1 : cur_dim];
    boss_load_check();
    memset(chests, 0, sizeof(chests));
    for (int c = 0; c < ex.nchest; c++) {
        Chest *s = &tc[c];
        if (!s->used || s->dim > 2 || !inb(s->x, s->y, s->z)) continue;
        for (int q = 0; q < 27; q++) if (s->s[q].id >= NB || !s->s[q].n) memset(&s->s[q], 0, sizeof(Slot));
        chests[c] = *s;
    }
    seed = h.seed; dayT = h.t; pl.x = h.px; pl.y = h.py; pl.z = h.pz; yaw = h.yaw; pitch = h.pitch;
    hp = h.hp; mode = h.mode ? 1 : 0; hot = (h.hot >= 0 && h.hot < 9) ? h.hot : 0;
    memcpy(inv, h.inv, sizeof(inv));
    for (int q = 0; q < 36; q++) if (inv[q].id >= NB || !inv[q].n) memset(&inv[q], 0, sizeof(Slot));
    pl.vx = pl.vy = pl.vz = 0; flying = 0; food = 20; sat = 5; exh = 0; airt = 10;
    spawnx = pl.x; spawny = pl.y; spawnz = pl.z;
    if (v3 || v4) { bedSet = sv.bedSet && inb(sv.bx, sv.by, sv.bz); bedX = sv.bx; bedY = sv.by; bedZ = sv.bz; wspawnx = sv.wx; wspawny = sv.wy; wspawnz = sv.wz; }
    else { bedSet = 0; wspawnx = pl.x; wspawny = pl.y; wspawnz = pl.z; }
    reset_entities();
    for (int z = 0; z < WZ; z++) for (int x = 0; x < WX; x++) update_top(x, z);
    sim_rescan();
    if (cur_dim == 3 && pl.y < 0.5f) { pl.x = VOID_X + 0.5f; pl.y = VOID_Y + 1.0f; pl.z = VOID_Z + 0.5f; pl.vx = pl.vy = pl.vz = 0; } /* eski kayit: dipte kaydedilmis */
    if (cur_dim == 3) { void_t = 30.0f; devil_start(1); } /* VOID'de kaydedildiyse Kara Seytan zaten gelmistir */
    if (cave.on && cave.state == 1) { /* acilirken kaydedildiyse acik say */
        u8 *keep = world;
        world = worlds[0];
        for (int y = 0; y <= 4; y++) for (int x = -1; x <= 1; x++)
            if (world[IDX(cave.x + x, cave.y + y, cave.z)] == SEAL) world[IDX(cave.x + x, cave.y + y, cave.z)] = AIR;
        world = keep;
        cave.state = 2;
    }
    portal_latch = 1; portal_t = fade_in = 0; zp_latch = 1; zp_t = 0;
    return 1;
}

/* ---- ray ---- */
typedef struct { int hit, x, y, z, px, py, pz; float dist; } Ray;
static void look_dir(float *dx, float *dy, float *dz) {
    *dx = -sinf(yaw) * cosf(pitch); *dy = sinf(pitch); *dz = -cosf(yaw) * cosf(pitch);
}
/* isin - kutu kesisimi; girdigi ekseni de verir */
static int ray_box(const float *e, const float *d, const int *c, u8 b, float *dist, int *axis) {
    float q[6], t0 = -1e9f, t1 = 1e9f;
    block_box(b, q);
    *axis = -1;
    for (int i = 0; i < 3; i++) {
        float o = e[i] - c[i];
        if (fabsf(d[i]) < 1e-6f) { if (o < q[i] || o > q[i + 3]) return 0; continue; }
        float a = (q[i] - o) / d[i], z = (q[i + 3] - o) / d[i];
        if (a > z) { float s = a; a = z; z = s; }
        if (a > t0) { t0 = a; *axis = i; }
        if (z < t1) t1 = z;
    }
    if (t0 > t1 || t1 < 0) return 0;
    if (t0 < 0) { t0 = 0; *axis = -1; }
    *dist = t0;
    return 1;
}
static Ray cast_ex(float reach, int hit_water) { /* voksel DDA: kesin ve hizli */
    Ray r; memset(&r, 0, sizeof(r));
    float d[3]; look_dir(&d[0], &d[1], &d[2]);
    float e[3] = {pl.x, pl.y + eyeH, pl.z};
    int c[3], st[3], last[3];
    float tmax[3], td[3];
    for (int i = 0; i < 3; i++) {
        c[i] = (int)floorf(e[i]); last[i] = c[i];
        st[i] = d[i] >= 0 ? 1 : -1;
        td[i] = fabsf(d[i]) > 1e-6f ? 1.0f / fabsf(d[i]) : 1e9f;
        tmax[i] = (d[i] >= 0 ? (c[i] + 1 - e[i]) : (e[i] - c[i])) * td[i];
    }
    float t = 0;
    while (t < reach) {
        u8 b = gb(c[0], c[1], c[2]);
        if (b != AIR && b != PORTAL && b != ZPORTAL && (!is_water(b) || (hit_water && b == WATER))) {
            float dist = t;
            int axis = -1, ok = 1;
            if (partial_b(b)) ok = ray_box(e, d, c, b, &dist, &axis) && dist < reach; /* bos kismindan gecilir */
            if (ok) {
                r.hit = 1; r.x = c[0]; r.y = c[1]; r.z = c[2];
                if (axis >= 0) { last[0] = c[0]; last[1] = c[1]; last[2] = c[2]; last[axis] -= st[axis]; }
                r.px = last[0]; r.py = last[1]; r.pz = last[2]; r.dist = dist;
                return r;
            }
        }
        int a = tmax[0] < tmax[1] ? (tmax[0] < tmax[2] ? 0 : 2) : (tmax[1] < tmax[2] ? 1 : 2);
        last[0] = c[0]; last[1] = c[1]; last[2] = c[2];
        c[a] += st[a]; t = tmax[a]; tmax[a] += td[a];
    }
    return r;
}
static Ray cast(float reach) { return cast_ex(reach, 0); }
static int mob_hostile(int t) { return t == MOB_ZOMBIE || t == MOB_SHEERHA; }
static float mob_hw(int t) { return t == MOB_ZOMBIE ? 0.3f : 0.4f; }
static float mob_h(int t) { return t == MOB_ZOMBIE ? 1.8f : (t == MOB_SHEEP ? 1.15f : 0.9f); }
static int mob_ray(float reach, float *dist) {
    float dx, dy, dz; look_dir(&dx, &dy, &dz);
    float ex = pl.x, ey = pl.y + eyeH, ez = pl.z;
    for (float t = 0.3f; t < reach; t += 0.1f) {
        float x = ex + dx * t, y = ey + dy * t, z = ez + dz * t;
        for (int i = 0; i < MAXMOB; i++) if (mobs[i].alive) {
            float h = mob_h(mobs[i].type), w = mob_hw(mobs[i].type) + 0.06f;
            if (fabsf(x - mobs[i].e.x) < w && fabsf(z - mobs[i].e.z) < w && y > mobs[i].e.y && y < mobs[i].e.y + h) { *dist = t; return i; }
        }
    }
    return -1;
}

static int tool_kind(u8 id) { return (id >= TOOL0 && id <= TOOL_LAST) ? (id - TOOL0) / 4 : -1; }
static int tool_tier(u8 id) { return (id - TOOL0) % 4; }
static int best_kind(u8 b) {
    switch (b) {
    case STONE: case COBBLE: case COAL: case IRON: case GOLD: case DIAMOND: case BRICK: case GLOW: case FURNACE: case SANDSTONE: case SBRICK: return 0;
    case LOG: case PLANKS: case BOOKS: case WORKBENCH: case CHEST ... CHEST_LAST: case DOOR ... DOOR_LAST: return 1;
    case GRASS: case DIRT: case SAND: case GRAVEL: case SNOW: case FARM: case FARM_WET: case MOSS: return 2;
    case OBSID: case CRYOBS: case NETHER: case MAGMA: case GOLDB: case ROCK: case DARKROCK: return 0;
    }
    return -1;
}
static int req_tier(u8 b) {
    switch (b) {
    case STONE: case COBBLE: case BRICK: case COAL: case FURNACE: case SANDSTONE: case SBRICK:
    case NETHER: case MAGMA: case ROCK: case DARKROCK: return 0;
    case IRON: return 1;
    case GOLD: case DIAMOND: case GOLDB: return 2;
    case OBSID: case CRYOBS: return 3;
    }
    return -1;
}
static int can_harvest(u8 b) {
    int rq = req_tier(b);
    if (rq < 0 || mode == 0) return 1;
    u8 h = inv[hot].id;
    return tool_kind(h) == 0 && tool_tier(h) >= rq;
}
static float break_time(u8 b) {
    float t = BI[b].h;
    u8 h = inv[hot].id;
    if (t <= 0) return 0;
    if (h == SHEARS) { if (b == LEAVES) return 0; if (b == WOOL) return 0.2f; }
    if (best_kind(b) >= 0 && tool_kind(h) == best_kind(b)) t /= (2 + 2 * tool_tier(h));
    if (!can_harvest(b)) t *= 3.0f;
    return t;
}
static float weapon_damage(void) {
    u8 h = inv[hot].id;
    int k = tool_kind(h);
    if (k < 0) return 2;
    float t = (float)tool_tier(h);
    return k == 3 ? 4 + t : (k == 1 ? 3 + t : 2 + t * 0.5f);
}
static int max_dur(u8 id) {
    static const int D[4] = {60, 130, 250, 1560};
    if (id == FSTEEL) return 64;
    if (id == SHEARS) return 238;
    if (id == HOE) return 130;
    return tool_kind(id) >= 0 ? D[tool_tier(id)] : 0;
}
static void wear(int a) {
    Slot *sl = &inv[hot];
    int mx = max_dur(sl->id);
    if (!mx || mode == 0) return;
    sl->d += a;
    if (sl->d >= mx) { sl->id = 0; sl->n = 0; sl->d = 0; say("ALETIN KIRILDI"); snd(SN_BREAKTOOL, 0.8f, 1.0f); }
}
/* blok sesi: kirma, koyma ve ayak sesinde kullanilir */
static int mat_snd(u8 b) {
    switch (b) {
    case GRASS: case DIRT: case LEAVES: case TALLGRASS: case ROSE: case DANDY: case CACTUS: case MOSS: case WHEAT ... CARROT_LAST: return SN_GRASS;
    case SAND: case GRAVEL: case SNOW: case FARM: case FARM_WET: return SN_SAND;
    case LOG: case PLANKS: case BOOKS: case WORKBENCH: case CHEST ... CHEST_LAST: case DOOR ... DOOR_LAST: return SN_WOOD;
    case GLASS: case GLOW: return SN_GLASS;
    case WOOL: case TNT: case FIRE: return SN_CLOTH;
    }
    return is_bed(b) ? SN_WOOD : SN_STONE;
}
static void do_break(int x, int y, int z) {
    u8 b = gb(x, y, z);
    if (b == AIR || unbreakable(b) || is_water(b)) return;
    if (mode == 1) exh += 0.005f;
    if (b == FIRE) { sb(x, y, z, AIR); return; }
    if (is_plant(b)) {
        if (mode == 1 && inv[hot].id == SHEARS && b == TALLGRASS) { spawn_stack(b, 1, 0, x + .5f, y + .4f, z + .5f); wear(1); }
        else plant_drop(x, y, z, b);
    } else if (mode == 1) {
        u8 d = drop_of(b);
        if (b == GRAVEL && rndf() < 0.10f) d = FLINT;
        if (b == LEAVES) { float q = rndf(); d = q < 0.06f ? APPLE : (q < 0.10f ? STICK : AIR); }
        if (inv[hot].id == SHEARS && b == LEAVES) { d = b; wear(1); }
        if (d && can_harvest(b)) spawn_item(d, x + .5f, y + .5f, z + .5f, rndf() * 2 - 1, 3, rndf() * 2 - 1, 0.3f);
        if (tool_kind(inv[hot].id) >= 0) wear(tool_kind(inv[hot].id) == 3 ? 2 : 1);
    }
    boss_noise(0.55f); /* blok kirmak ses cikarir */
    spawn_particles(x, y, z, b);
    snd_at(inv[hot].id == SHEARS && (b == LEAVES || b == WOOL) ? SN_SHEAR : mat_snd(b), x + .5f, y + .5f, z + .5f, 0.9f, 0.9f + rndf() * 0.2f);
    sb(x, y, z, AIR); /* ustundeki bitki, kapi, kum vb. block_changed ile islenir */
    for (int yy = y + 1; gb(x, yy, z) == CACTUS; yy++) { /* destegi kalmayan kaktus dokulur */
        if (mode == 1) spawn_item(CACTUS, x + .5f, yy + .5f, z + .5f, rndf() * 2 - 1, 2, rndf() * 2 - 1, 0.3f);
        sb(x, yy, z, AIR);
    }
}
static int vis_to_slot(int c) { return vis_slot_order(c); } /* gorsel sira -> slot */
static void drop_slot(int si) {
    Slot *s = &inv[si];
    if (!s->id || !s->n) return;
    float dx, dy, dz; look_dir(&dx, &dy, &dz);
    spawn_d = s->d;
    spawn_item(s->id, pl.x + dx * 0.6f, pl.y + 1.4f + dy * 0.6f, pl.z + dz * 0.6f, dx * 6, dy * 6 + 2, dz * 6, 1.2f);
    if (mode == 1 && --s->n == 0) { s->id = 0; s->d = 0; }
}
static void drop_hand(void) { drop_slot(hot); }

/* ---- guncelleme ---- */
static int night(void) { return dayf < 0.35f; }

static void open_craft(int station) {
    craftSt = station; build_recipes(station); recCur = 0; state = ST_CRAFT;
    snd(station == 1 ? SN_WOOD : SN_STONE, 0.7f, 0.8f);
}
static void use_bed(int x, int y, int z) {
    if (cur_dim) { say("KARANLIKTA UYUYAMAZSIN"); return; }
    bedSet = 1; bedX = x; bedY = y; bedZ = z;
    if (!(night() || timeMode == 2)) { say("DOGMA NOKTASI AYARLANDI - GECE UYU"); snd(SN_CLOTH, 0.8f, 1.0f); return; }
    if (mode == 1)
        for (int i = 0; i < MAXMOB; i++) if (mobs[i].alive && mob_hostile(mobs[i].type)) {
            float dx = mobs[i].e.x - x, dy = mobs[i].e.y - y, dz = mobs[i].e.z - z;
            if (dx * dx + dy * dy + dz * dz < 64) { say("YAKINDA CANAVAR VAR!"); return; }
        }
    state = ST_SLEEP; sleepT = 0;
    snd(SN_SLEEP, 0.8f, 1.0f);
}
static void update_sleep(float dt) {
    float before = sleepT;
    sleepT += dt;
    if (before < 1.5f && sleepT >= 1.5f) { /* ekran kararinca sabah olur */
        dayT = 0.03f; timeMode = 0; dayf = clampf(sinf(dayT * 2 * PI) * 2.0f + 0.4f, 0, 1);
        for (int i = 0; i < MAXMOB; i++) if (mob_hostile(mobs[i].type)) mobs[i].alive = 0;
        if (mode == 1 && hp < 20) hp = fminf(20, hp + 6);
    }
    if (sleepT >= 2.6f) { state = ST_PLAY; say("GUNAYDIN"); }
}
static void shear_sheep(Mob *m) {
    if (m->shorn > 0) { say("YUNU HENUZ UZAMADI"); return; }
    int cnt = 1 + (int)(rndf() * 3);
    for (int q = 0; q < cnt; q++) spawn_item(WOOL, m->e.x, m->e.y + 0.9f, m->e.z, rndf() * 3 - 1.5f, 3.5f, rndf() * 3 - 1.5f, 0.4f);
    m->shorn = 60 + rndf() * 40;
    snd_at(SN_SHEAR, m->e.x, m->e.y + 0.6f, m->e.z, 1.0f, 1.0f);
    snd_at(SN_BAA, m->e.x, m->e.y + 0.6f, m->e.z, 0.7f, 1.1f);
    wear(1);
}
static int mob_voice(int t) { return t == MOB_PIG ? SN_OINK : (t == MOB_SHEEP ? SN_BAA : (t == MOB_ZOMBIE ? SN_GROAN : SN_BEEP)); }
static void attack_mob(Mob *m) {
    m->hp -= mode == 0 ? 20 : weapon_damage(); m->hurt = 0.35f; m->panic = 4.0f;
    float dx, dy, dz; look_dir(&dx, &dy, &dz);
    m->e.vx = dx * 7; m->e.vz = dz * 7; m->e.vy = 5;
    snd_at(SN_HIT, m->e.x, m->e.y + 0.5f, m->e.z, 0.9f, 1.0f);
    snd_at(mob_voice(m->type), m->e.x, m->e.y + 0.5f, m->e.z, 0.8f, 1.25f);
    if (mode == 1) { exh += 0.1f; if (tool_kind(inv[hot].id) >= 0) wear(tool_kind(inv[hot].id) == 3 ? 1 : 2); }
    if (m->hp > 0) return;
    m->alive = 0;
    if (mode != 1) return;
    u8 dr[2] = {AIR, AIR}; int cnt[2] = {0, 0};
    if (m->type == MOB_PIG) { dr[0] = PORK; cnt[0] = 1 + (int)(rndf() * 2); }
    else if (m->type == MOB_SHEEP) { dr[0] = PORK; cnt[0] = 1; if (m->shorn <= 0) { dr[1] = WOOL; cnt[1] = 1; } }
    else if (m->type == MOB_SHEERHA) { dr[0] = POWDER; cnt[0] = (int)(rndf() * 3); }
    else if (rndf() < 0.08f) { dr[0] = INGOT_I; cnt[0] = 1; }
    for (int k = 0; k < 2; k++)
        for (int q = 0; q < cnt[k]; q++) spawn_item(dr[k], m->e.x, m->e.y + 0.5f, m->e.z, rndf() * 2 - 1, 3, rndf() * 2 - 1, 0.3f);
}
/* oyuncunun govdesi (x,y,z)'ye konacak blogun dolu kismiyla cakisiyor mu */
static int body_in(const Ent *e, float hw, float h, int x, int y, int z, u8 b) {
    float q[6]; block_box(b, q);
    return e->x + hw > x + q[0] && e->x - hw < x + q[3] && e->z + hw > z + q[2] && e->z - hw < z + q[5] &&
           e->y + h > y + q[1] && e->y < y + q[4];
}
static int look_dir4(void) { /* 0:+x 1:-x 2:+z 3:-z */
    float fx = -sinf(yaw), fz = -cosf(yaw);
    return fabsf(fx) > fabsf(fz) ? (fx > 0 ? 0 : 1) : (fz > 0 ? 2 : 3);
}
static void toggle_door(int x, int y, int z) {
    u8 b = gb(x, y, z);
    if (!is_door(b)) return;
    if ((b - DOOR) & 8) y--;
    u8 lo = gb(x, y, z);
    if (!is_door(lo)) return;
    int s = (lo - DOOR) ^ 4;
    u8 nlo = DOOR + s, nhi = DOOR + (s | 8);
    int blocked = body_in(&pl, 0.3f, 1.8f, x, y, z, nlo) || body_in(&pl, 0.3f, 1.8f, x, y + 1, z, nhi);
    for (int i = 0; i < MAXMOB; i++)
        if (mobs[i].alive && body_in(&mobs[i].e, mob_hw(mobs[i].type), mob_h(mobs[i].type), x, y, z, nlo)) blocked = 1;
    if (blocked) { say("KAPININ ONUNDE BIRI VAR"); return; }
    sb(x, y, z, nlo); sb(x, y + 1, z, nhi);
    snd_at(SN_DOOR, x + .5f, y + 1.0f, z + .5f, 0.9f, (s & 4) ? 1.1f : 0.85f);
}
static void open_chest(int x, int y, int z) {
    Chest *c = chest_new(x, y, z);
    if (!c) { say("SANDIK ACILAMADI"); return; }
    open_ch = (int)(c - chests); chest_cur = 0; state = ST_CHEST;
    snd_at(SN_CHEST, x + .5f, y + .5f, z + .5f, 0.9f, 1.0f);
}
static void chest_move(int one) { /* imlecteki yigini (veya bir tanesini) diger tarafa aktarir */
    if (open_ch < 0) return;
    Chest *c = &chests[open_ch];
    Slot *s = chest_cur < 27 ? &c->s[chest_cur] : &inv[vis_to_slot(chest_cur - 27)];
    if (!s->id || !s->n) return;
    int n = one ? 1 : s->n, left = n;
    if (chest_cur < 27) { add_d = s->d; left = add_item(s->id, n); }
    else {
        int mx = maxs(s->id);
        for (int i = 0; i < 27 && left > 0; i++)
            if (c->s[i].id == s->id && c->s[i].n < mx) { int t = mx - c->s[i].n; if (t > left) t = left; c->s[i].n += t; left -= t; }
        for (int i = 0; i < 27 && left > 0; i++)
            if (!c->s[i].id) { int t = left > mx ? mx : left; c->s[i] = *s; c->s[i].n = t; left -= t; }
    }
    if (left == n) { say(chest_cur < 27 ? "ENVANTER DOLU" : "SANDIK DOLU"); return; }
    s->n -= n - left;
    if (!s->n) memset(s, 0, sizeof(*s));
    snd(SN_PICK, 0.45f, 1.1f);
}
static void use_up_hand(void) { if (mode == 1 && --inv[hot].n == 0) inv[hot].id = 0; }
static void place_block(const Ray *r) {
    u8 id = inv[hot].id;
    int x = r->px, y = r->py, z = r->pz;
    if (gb(r->x, r->y, r->z) == TALLGRASS && id != TALLGRASS) { x = r->x; y = r->y; z = r->z; } /* cimin yerine koy */
    u8 pb = gb(x, y, z);
#define REPL(b) ((b) == AIR || is_water(b) || (b) == FIRE || is_plant(b))
    if (is_bed(id)) { /* iki blokluk yatak: bakis yonune dogru uzanir */
        int dir = look_dir4();
        int hx = x + BDX[dir], hz = z + BDZ[dir];
        u8 hb = gb(hx, y, hz);
        int free_ = inb(x, y, z) && inb(hx, y, hz) && REPL(pb) && REPL(hb);
        if (!free_ || !solid_b(gb(x, y - 1, z)) || !solid_b(gb(hx, y - 1, hz))) { say("YATAK ICIN 2 BLOKLUK DUZ YER GEREKLI"); return; }
        if (body_in(&pl, 0.3f, 1.8f, x, y, z, BED) || body_in(&pl, 0.3f, 1.8f, hx, y, hz, BED)) return;
        sb(x, y, z, BED + dir); sb(hx, y, hz, BED + 4 + dir);
        useLock = 1;
    } else if (is_door(id)) {
        int dir = look_dir4();
        if (!inb(x, y + 1, z) || !REPL(pb) || !REPL(gb(x, y + 1, z)) || !solid_b(gb(x, y - 1, z)) || partial_b(gb(x, y - 1, z))) { say("KAPI ICIN SAGLAM ZEMIN GEREKLI"); useLock = 1; return; }
        if (body_in(&pl, 0.3f, 1.8f, x, y, z, DOOR + dir) || body_in(&pl, 0.3f, 1.8f, x, y + 1, z, DOOR + 8 + dir)) return;
        sb(x, y, z, DOOR + dir); sb(x, y + 1, z, DOOR + 8 + dir);
        useLock = 1;
    } else {
        u8 put = is_chest(id) ? CHEST + look_dir4() : id;
        int ok = inb(x, y, z) && pb != put && REPL(pb) && !(solid_b(put) && body_in(&pl, 0.3f, 1.8f, x, y, z, put));
        if (is_plant(put) && (is_water(pb) || !can_stay(put, gb(x, y - 1, z)))) ok = 0;
        if (!ok) return;
        if (is_chest(put) && !chest_new(x, y, z)) { say("COK FAZLA SANDIK VAR"); useLock = 1; return; }
        if (put == FIRE) set_fire(x, y, z); else sb(x, y, z, put);
    }
#undef REPL
    snd_at(mat_snd(id), x + .5f, y + .5f, z + .5f, 0.7f, 0.8f);
    snd_at(SN_PLACE, x + .5f, y + .5f, z + .5f, 0.6f, 1.0f);
    boss_noise(0.6f); /* blok koymak ses cikarir */
    use_up_hand();
}
/* elde tutulan esyanin dunyada kullanimi (capa, tohum, kova). 1: L islendi */
static int use_item(const Ray *r, u32 B, u32 pr) {
    u8 id = inv[hot].id;
    u8 tb = r->hit ? gb(r->x, r->y, r->z) : AIR;
    int press = (pr & PSP_CTRL_LTRIGGER) != 0;
    if (id == HOE) {
        if (!press || !r->hit) return 1;
        int y = r->y;
        if (is_plant(tb) && !is_crop(tb)) y--;
        u8 g = gb(r->x, y, r->z), up = gb(r->x, y + 1, r->z);
        if ((g == GRASS || g == DIRT || g == MOSS) && (up == AIR || up == TALLGRASS)) {
            if (up == TALLGRASS) { plant_drop(r->x, y + 1, r->z, up); sb(r->x, y + 1, r->z, AIR); }
            sb(r->x, y, r->z, farm_wet(r->x, y, r->z) ? FARM_WET : FARM);
            spawn_particles(r->x, y, r->z, DIRT);
            snd_at(SN_SAND, r->x + .5f, y + 1.0f, r->z + .5f, 0.9f, 0.8f);
            wear(1);
        }
        return 1;
    }
    if ((id == SEEDS || id == CARROTI) && r->hit && is_farm(tb)) { /* L basili: sirayla ek */
        if ((B & PSP_CTRL_LTRIGGER) && !useLock && placecd <= 0 && gb(r->x, r->y + 1, r->z) == AIR) {
            placecd = 0.22f;
            sb(r->x, r->y + 1, r->z, id == SEEDS ? WHEAT : CARROT);
            snd_at(SN_GRASS, r->x + .5f, r->y + 1.0f, r->z + .5f, 0.7f, 1.3f);
            use_up_hand();
        }
        return 1;
    }
    if (id == SEEDS) { if (press) say("TOHUM TARLAYA EKILIR (CAPA KULLAN)"); return 1; }
    if (id == BUCKET) {
        if (!press) return 1;
        Ray w = cast_ex(5.0f, 1);
        if (w.hit && gb(w.x, w.y, w.z) == WATER) {
            sb(w.x, w.y, w.z, AIR);
            inv[hot].id = WBUCKET;
            snd_at(SN_SPLASH, w.x + .5f, w.y + .5f, w.z + .5f, 0.8f, 1.3f);
        }
        return 1;
    }
    if (id == WBUCKET) {
        if (!press || !r->hit) return 1;
        int x = r->px, y = r->py, z = r->pz;
        if (is_plant(tb)) { x = r->x; y = r->y; z = r->z; }
        u8 b = gb(x, y, z);
        if (inb(x, y, z) && b != WATER && (water_replaces(b) || is_water(b))) {
            if (is_plant(b)) plant_drop(x, y, z, b);
            sb(x, y, z, WATER);
            if (mode == 1) inv[hot].id = BUCKET;
            snd_at(SN_SPLASH, x + .5f, y + .5f, z + .5f, 0.8f, 1.0f);
        }
        return 1;
    }
    return 0;
}
static void update_player(float dt, const SceCtrlData *pad, u32 pr) {
    u32 B = pad->Buttons;
    float sx = (pad->Lx - 128) / 128.0f, sy = (pad->Ly - 128) / 128.0f;
    if (fabsf(sx) < 0.2f) sx = 0;
    if (fabsf(sy) < 0.2f) sy = 0;
    { /* sag analog: bakis (olu bolge + egri: ince nisan icin) */
        float ls = (1.4f + lookSens * 0.35f) * dt * 1.7f;
        float rx = pad->Rx, ry = pad->Ry;
        float ax = fabsf(rx), ay = fabsf(ry);
        rx = ax < 0.15f ? 0.0f : (rx < 0 ? -1.0f : 1.0f) * ((ax - 0.15f) / 0.85f);
        ry = ay < 0.15f ? 0.0f : (ry < 0 ? -1.0f : 1.0f) * ((ay - 0.15f) / 0.85f);
        rx *= fabsf(rx); ry *= fabsf(ry);
        yaw -= rx * ls;
        pitch += ry * ls;
        pitch = clampf(pitch, -1.5f, 1.5f);
    }
    if (pr & PSP_CTRL_LEFT) { hot = (hot + 8) % 9; nameT = 1.5f; }
    if (pr & PSP_CTRL_RIGHT) { hot = (hot + 1) % 9; nameT = 1.5f; }
    if (pr & PSP_CTRL_UP) sprint = !sprint;
    /* analogu iki kez ileri it: kos; ileri birakilinca biter */
    int fwd = fwdHeld ? sy < -0.3f : sy < -0.6f;
    if (fwd && !fwdHeld) { if (gt - fwdTap < 0.4f) sprint = 1; fwdTap = gt; }
    if (!fwd && fwdHeld) sprint = 0;
    fwdHeld = fwd;
    if (pr & PSP_CTRL_START) {
        if (mode == 0 && gt - lastStart < 0.3f) { flying = !flying; pl.vy = 0; say(flying ? "UCUS ACIK" : "UCUS KAPALI"); }
        lastStart = gt;
    }
    sneak = (B & PSP_CTRL_DOWN) && !flying;
    if (!(B & PSP_CTRL_LTRIGGER)) useLock = 0;
    eyeH += ((sneak ? 1.27f : 1.62f) - eyeH) * clampf(12 * dt, 0, 1);
    int inw = in_water(pl.x, pl.y + 0.3f, pl.z);
    headW = in_water(pl.x, pl.y + eyeH, pl.z);
    float mag = clampf(sqrtf(sx * sx + sy * sy), 0, 1);
    if (mag < 0.1f) sprint = 0;
    if (sneak || (mode == 1 && food <= 6)) sprint = 0;
    fovAdd += ((sprint ? 9.0f : 0.0f) - fovAdd) * clampf(8 * dt, 0, 1);
    float fx = -sinf(yaw), fz = -cosf(yaw), rx = cosf(yaw), rz = -sinf(yaw);
    float wx = fx * (-sy) + rx * sx, wz = fz * (-sy) + rz * sx;
    float wl = sqrtf(wx * wx + wz * wz);
    if (wl > 0) { wx /= wl; wz /= wl; }
    float speed = 4.3f;
    if (sprint) speed = 5.8f;
    if (sneak) speed = 1.3f;
    if (inw) speed = 2.6f;
    if (flying) speed = sprint ? 18.0f : 11.0f;
    float k = flying ? 8 : (pl.ground ? 14 : 4);
    float a = clampf(k * dt, 0, 1);
    float flx = 0, flz = 0;
    if (!flying) water_flow(pl.x, pl.y + 0.1f, pl.z, &flx, &flz); /* akinti surukler */
    pl.vx += (wx * speed * mag + flx * 1.7f - pl.vx) * a;
    pl.vz += (wz * speed * mag + flz * 1.7f - pl.vz) * a;
    if (sneak && pl.ground && !inw) { /* comelirken kenardan dusme */
        if (!box_hit(pl.x + pl.vx * dt, pl.y - 0.5f, pl.z, 0.3f, 0.0f)) pl.vx = 0;
        if (!box_hit(pl.x, pl.y - 0.5f, pl.z + pl.vz * dt, 0.3f, 0.0f)) pl.vz = 0;
    }
    int jump = (B & PSP_CTRL_START) != 0;
    if (autoJump && !jump && !flying && !inw && !sneak && pl.ground && mag > 0.4f) { /* tek blokluk basamak */
        float ax = pl.x + wx * 0.45f, az = pl.z + wz * 0.45f;
        if (box_hit(ax, pl.y + 0.05f, az, 0.3f, 0.9f) && !box_hit(ax, pl.y + 1.05f, az, 0.3f, 1.8f) &&
            !box_hit(pl.x, pl.y + 1.05f, pl.z, 0.3f, 1.8f)) jump = 1;
    }
    if (flying) {
        pl.vy = jump ? 7 : ((B & PSP_CTRL_DOWN) ? -7 : 0);
    } else if (inw) {
        pl.vy -= 5 * dt;
        if (jump) pl.vy += 20 * dt;
        if (jump && !headW) pl.vy = fmaxf(pl.vy, 5.5f);
        pl.vy = clampf(pl.vy, -3, 5.5f);
    } else {
        pl.vy -= 28 * dt;
        { float vmin = fin.softland ? -12.0f : -40.0f; if (pl.vy < vmin) pl.vy = vmin; } /* VOID'e dusus: yumusak inis */
        if (jump && pl.ground) { pl.vy = 8.5f; exh += sprint ? 0.2f : 0.05f; boss_noise(0.6f); }
    }
    int was = pl.ground;
    int gnd = 0; /* ground bayragi iki alt adimda da korunmali (zipla hatasi) */
    for (int i = 0; i < 2; i++) { phys_move(&pl, 0.3f, 1.8f, dt * 0.5f); gnd |= pl.ground; }
    pl.ground = gnd;
    unstick(&pl, 0.3f, 1.8f);
    pl.x = clampf(pl.x, 0.31f, WX - 0.31f); pl.z = clampf(pl.z, 0.31f, WZ - 0.31f);
    if (pl.y > 120) pl.y = 120;
    /* dunyanin disi (y < 0) kati sayilir: oyuncu en altta gorunmez bir zemine (y = 0) iner */
    int bottom = pl.y < 0.5f && (cur_dim == 3 || (cur_dim == 1 && fin.stage == 2));
    if (pl.ground && !was && mode == 1 && !flying && !inw && !bottom && pl.impact < -13) hurt((-pl.impact - 13) * 0.7f);
    if (bottom && cur_dim == 3) { /* VOID'de dibe dusen aninda olur (yaratici modda da) */
        hp = 0; state = ST_DEAD; flying = 0; pl.vx = pl.vy = pl.vz = 0;
        snd(SN_HURT, 1.0f, 0.6f);
        return;
    }
    if (pl.y < -20 && !(cur_dim == 1 && fin.stage == 2)) { pl.x = spawnx; pl.y = spawny; pl.z = spawnz; hurt(4); }
    if (inw && !wasInWater && pl.vy < -2.0f) snd(SN_SPLASH, 0.7f, 1.0f);
    wasInWater = inw;
    /* hayatta kalma */
    if (inv_t > 0) inv_t -= dt;
    if (mode == 1) {
        if (headW) {
            airt -= dt;
            if (airt <= 0) { airt = 0; drownT += dt; if (drownT >= 1.0f) { drownT = 0; hurt(2); } }
        } else { airt = fminf(10, airt + dt * 4); drownT = 0; }
        /* kaktus batar */
        cactusT -= dt;
        if (cactusT <= 0) {
            int hit = 0;
            for (int yy = (int)floorf(pl.y - 0.05f); yy <= (int)floorf(pl.y + 1.8f); yy++)
                for (int zz = (int)floorf(pl.z - 0.36f); zz <= (int)floorf(pl.z + 0.36f); zz++)
                    for (int xx = (int)floorf(pl.x - 0.36f); xx <= (int)floorf(pl.x + 0.36f); xx++)
                        if (gb(xx, yy, zz) == CACTUS) hit = 1;
            if (pl.ground && !sneak && gb((int)floorf(pl.x), (int)floorf(pl.y - 0.1f), (int)floorf(pl.z)) == MAGMA) hit = 1;
            u8 eb = gb((int)floorf(pl.x), (int)floorf(pl.y + eyeH), (int)floorf(pl.z));
            if (solid_b(eb) && !partial_b(eb)) hit = 1; /* blok icinde bogulma */
            if (hit) { hurt(1); cactusT = 0.6f; }
        }
        /* aclik */
        if (sprint && pl.ground && mag > 0.1f) exh += sqrtf(pl.vx * pl.vx + pl.vz * pl.vz) * dt * 0.1f;
        if (exh >= 4) { exh -= 4; if (sat > 0) sat = fmaxf(0, sat - 1); else food = fmaxf(0, food - 1); }
        if (food >= 18 && hp < 20) { hp = fminf(20, hp + 0.25f * dt); exh += 1.5f * dt; starveT = 0; }
        else if (food <= 0) { starveT += dt; if (starveT >= 4) { starveT = 0; if (hp > 1) hurt(1); } }
        else starveT = 0;
    } else { hp = 20; airt = 10; food = 20; exh = 0; }
    /* kir / saldir / koy */
    atkcd -= dt; brkcd -= dt; placecd -= dt;
    /* el animasyonu: vurus, esya degistirme, yururken sallanma */
    if ((B & PSP_CTRL_RTRIGGER) && swingP <= 0) swingP = 0.001f;
    if ((pr & PSP_CTRL_LTRIGGER) && swingP <= 0) swingP = 0.001f;
    if (swingP > 0) { swingP += dt / 0.30f; if (swingP >= 1) swingP = (B & PSP_CTRL_RTRIGGER) ? 0.001f : 0; }
    if (hot != lastHot || inv[hot].id != lastHotId) { lastHot = hot; lastHotId = inv[hot].id; equipT = 1; }
    equipT = fmaxf(0, equipT - dt * 4.5f);
    handSpd += ((pl.ground ? sqrtf(pl.vx * pl.vx + pl.vz * pl.vz) : 0) - handSpd) * clampf(10 * dt, 0, 1);
    bobT += handSpd * dt * 1.7f;
    if ((int)(bobT / PI) != stepN) { /* ayak sesi */
        stepN = (int)(bobT / PI);
        u8 under = gb((int)floorf(pl.x), (int)floorf(pl.y - 0.1f), (int)floorf(pl.z));
        if (pl.ground && handSpd > 1.0f && !sneak && under != AIR) {
            snd(mat_snd(under), 0.22f, 0.75f + rndf() * 0.15f);
            boss_noise(sprint ? 0.34f : 0.22f); /* comelerek yurumek sessizdir */
        }
    }
    Ray r = cast(5.0f);
    float md = 0;
    int mi = mob_ray(4.0f, &md);
    if (mi >= 0 && r.hit && md >= r.dist) mi = -1;
    mobTag = (mi >= 0 && mobs[mi].type == MOB_SHEERHA) ? "SHEERHA" : NULL;
    float bdist = 0; int bh = boss_ray(5.0f, &bdist); /* nisan alinan boss */
    if (bh && r.hit && bdist >= r.dist) bh = 0;
    if (bh && mi >= 0 && bdist >= md) bh = 0;
    if (bh) { mi = -1; mobTag = "KARA SHEERHA"; }
    float ddist = 0; int dwh = 0; int dh = devil_ray(6.0f, &ddist, &dwh); /* nisan alinan Kara Seytan eli */
    if (dh && r.hit && ddist >= r.dist) dh = 0;
    if (dh && mi >= 0 && ddist >= md) dh = 0;
    if (dh) { mi = -1; bh = 0; mobTag = "KARA SEYTAN"; }
    if (B & PSP_CTRL_RTRIGGER) { /* R: kir / saldir */
        if (dh) {
            brk_p = 0;
            if (atkcd <= 0) {
                atkcd = 0.45f; devil_hit(dwh, mode == 0 ? 12.0f : weapon_damage());
                if (mode == 1) { exh += 0.1f; if (tool_kind(inv[hot].id) >= 0) wear(tool_kind(inv[hot].id) == 3 ? 1 : 2); }
            }
        } else if (bh) {
            brk_p = 0;
            if (atkcd <= 0) {
                atkcd = 0.45f; boss_hit(mode == 0 ? 12.0f : weapon_damage());
                if (mode == 1) { exh += 0.1f; if (tool_kind(inv[hot].id) >= 0) wear(tool_kind(inv[hot].id) == 3 ? 1 : 2); }
            }
        } else if (mi >= 0) {
            brk_p = 0;
            if (atkcd <= 0) { atkcd = 0.45f; attack_mob(&mobs[mi]); }
        } else if (r.hit && !unbreakable(gb(r.x, r.y, r.z))) {
            if (r.x != brk_x || r.y != brk_y || r.z != brk_z) { brk_x = r.x; brk_y = r.y; brk_z = r.z; brk_p = 0; }
            float need = mode == 0 ? 0 : break_time(gb(r.x, r.y, r.z));
            if (need <= 0) { if (brkcd <= 0) { do_break(r.x, r.y, r.z); brkcd = 0.22f; } }
            else {
                float before = brk_p;
                brk_p += dt;
                if ((int)(brk_p / 0.25f) != (int)(before / 0.25f)) snd_at(mat_snd(gb(r.x, r.y, r.z)), r.x + .5f, r.y + .5f, r.z + .5f, 0.35f, 1.25f);
                if (brk_p >= need) { do_break(r.x, r.y, r.z); brk_p = 0; }
            }
        } else brk_p = 0;
    } else { brk_p = 0; brk_x = -1; }

    u8 hid = inv[hot].id;
    u8 tb = r.hit ? gb(r.x, r.y, r.z) : AIR;
    hint = NULL;
    enum { A_NONE, A_SHEAR, A_GEM, A_BENCH, A_FURN, A_BED, A_CHEST, A_DOOR } act = A_NONE;
    int sealed = cave.on && cur_dim == 0 && !cave.state && r.hit;
    /* anahtar cekirdegi sunak tasina ya da onundeki zemine konur */
    int on_spot = sealed && (tb == ALTAR || (r.x == cave.x && r.y == cave.y - 1 && (r.z == cave.z + 4 || r.z == cave.z + 5)));
    if (mi >= 0 && mobs[mi].type == MOB_SHEEP && hid == SHEARS) { hint = "L: KIRP"; act = A_SHEAR; }
    else if (on_spot && hid == KEYCORE) { hint = "L: ANAHTAR CEKIRDEGINI TASIN ONUNE KOY"; act = A_GEM; }
    else if (sealed && tb == ALTAR) hint = "TASIN ONUNE ANAHTAR CEKIRDEGI KOY";
    else if (sealed && tb == SEAL) hint = "MUHURLU: TASA ANAHTAR CEKIRDEGI KOY";
    else if (!sneak && tb == WORKBENCH) { hint = "L: URETIM"; act = A_BENCH; }
    else if (!sneak && tb == FURNACE) { hint = "L: ERIT / PISIR"; act = A_FURN; }
    else if (!sneak && is_bed(tb)) { hint = "L: UYU"; act = A_BED; }
    else if (!sneak && is_chest(tb)) { hint = "L: SANDIK"; act = A_CHEST; }
    else if (!sneak && is_door(tb)) { hint = "L: KAPI"; act = A_DOOR; }
    if ((pr & PSP_CTRL_LTRIGGER) && act != A_NONE) { /* L: etkilesim */
        useLock = 1; eatT = 0;
        switch (act) {
        case A_SHEAR: shear_sheep(&mobs[mi]); break;
        case A_GEM: use_up_hand(); gate_start(); break;
        case A_BENCH: open_craft(1); break;
        case A_FURN: open_craft(2); break;
        case A_BED: use_bed(r.x, r.y, r.z); break;
        case A_CHEST: open_chest(r.x, r.y, r.z); break;
        case A_DOOR: toggle_door(r.x, r.y, r.z); break;
        default: break;
        }
        return;
    }
    if ((pr & PSP_CTRL_LTRIGGER) && mi >= 0 && mobs[mi].type == MOB_SHEEP) say("KIRPMAK ICIN MAKAS GEREKLI");
    if (mi < 0 && use_item(&r, B, pr)) { eatT = 0; return; }
    if (hid == FSTEEL && (pr & PSP_CTRL_LTRIGGER) && r.hit) { /* cakmak: TNT yak / ates cikar */
        if (tb == TNT) { snd(SN_IGNITE, 0.8f, 1.0f); prime_tnt(r.x, r.y, r.z, 3.5f); wear(1); }
        else if (gb(r.px, r.py, r.pz) == AIR) { snd(SN_IGNITE, 0.8f, 1.0f); add_fire(r.px, r.py, r.pz); wear(1); }
    }
    if ((hid == PORK || hid == COOKED || hid == APPLE || hid == BREAD || hid == CARROTI) && mode == 1 && food < 20 && (B & PSP_CTRL_LTRIGGER) && !useLock) {
        eatT += dt; eatSndT -= dt;
        if (eatSndT <= 0) { eatSndT = 0.35f; snd(SN_EAT, 0.7f, 0.85f + rndf() * 0.3f); }
        if (eatT >= 1.6f) {
            eatT = 0;
            snd(SN_BURP, 0.6f, 1.0f);
            float fv = hid == COOKED ? 8 : (hid == BREAD ? 6 : (hid == APPLE ? 4 : 3));
            float sv = hid == COOKED ? 12.8f : (hid == BREAD ? 7.2f : (hid == APPLE ? 2.4f : (hid == CARROTI ? 3.6f : 1.8f)));
            food = fminf(20, food + fv); sat = fminf(food, sat + sv);
            if (--inv[hot].n == 0) inv[hot].id = 0;
        }
    } else { eatT = 0; eatSndT = 0; }
    if ((B & PSP_CTRL_LTRIGGER) && !useLock && placecd <= 0 && mi < 0 && r.hit && is_block(inv[hot].id) && inv[hot].n > 0) {
        placecd = 0.22f;
        place_block(&r);
    }
}

static void spawn_mob(int type, float x, float y, float z) {
    for (int i = 0; i < MAXMOB; i++) if (!mobs[i].alive) {
        memset(&mobs[i], 0, sizeof(Mob));
        mobs[i].alive = 1; mobs[i].type = type; mobs[i].hp = mob_hostile(type) ? 20 : 10;
        mobs[i].e.x = x; mobs[i].e.y = y; mobs[i].e.z = z;
        mobs[i].yaw = rndf() * 2 * PI; mobs[i].voice = 2 + rndf() * 10;
        return;
    }
}
static void try_spawn(void) {
    int passive = 0, cnt = 0;
    for (int i = 0; i < MAXMOB; i++) if (mobs[i].alive) { cnt++; if (!mob_hostile(mobs[i].type)) passive++; }
    if (cnt >= MAXMOB) return;
    float a = rndf() * 2 * PI, d = 14 + rndf() * 22;
    int x = (int)(pl.x + cosf(a) * d), z = (int)(pl.z + sinf(a) * d);
    if (x < 2 || z < 2 || x >= WX - 2 || z >= WZ - 2) return;
    int y = topy[x + WX * z];
    if (y < 0 || (gb(x, y + 1, z) != AIR && !is_plant(gb(x, y + 1, z))) || gb(x, y + 2, z) != AIR) return;
    if (night() && cnt - passive < 8 && rndf() < 0.7f) spawn_mob(rndf() < 0.3f ? MOB_SHEERHA : MOB_ZOMBIE, x + .5f, y + 1, z + .5f);
    else if (passive < 10 && !night() && gb(x, y, z) == GRASS) spawn_mob(rndf() < 0.55f ? MOB_SHEEP : MOB_PIG, x + .5f, y + 1, z + .5f);
}
static void update_mobs(float dt) {
    spawnT -= dt;
    if (spawnT <= 0) { spawnT = 3; if (!cur_dim) try_spawn(); }
    for (int i = 0; i < MAXMOB; i++) {
        Mob *m = &mobs[i];
        if (!m->alive) continue;
        float dx = pl.x - m->e.x, dz = pl.z - m->e.z, d = sqrtf(dx * dx + dz * dz) + 0.001f;
        if (d > 80) { m->alive = 0; continue; }
        if (d > 48) continue; /* uzaktaki yaratiklar islenmez */
        if (m->hurt > 0) m->hurt -= dt;
        if (m->panic > 0) m->panic -= dt;
        if (m->shorn > 0) m->shorn -= dt;
        m->voice -= dt;
        if (m->voice <= 0) {
            m->voice = 6 + rndf() * 12;
            if (m->type != MOB_SHEERHA) snd_at(mob_voice(m->type), m->e.x, m->e.y + 0.8f, m->e.z, 0.6f, 0.9f + rndf() * 0.25f);
        }
        /* yaratici modda hicbir yaratik oyuncuyu hedef almaz */
        int angry = mode == 1 && mob_hostile(m->type);
        float wx = 0, wz = 0, sp = 1.1f;
        if (angry && m->type == MOB_SHEERHA) { /* patlayici bocek */
            sp = 2.3f;
            if (d < 24) { wx = dx / d; wz = dz / d; }
            if (d < 3.0f && fabsf(pl.y - m->e.y) < 2.0f) {
                float before = m->atk;
                m->atk += dt; wx = wz = 0;
                if (before == 0) snd_at(SN_FUSE, m->e.x, m->e.y + 0.5f, m->e.z, 0.9f, 0.7f);
                if (before == 0 || (int)(m->atk * m->atk * 5) != (int)(before * before * 5))
                    snd_at(SN_BEEP, m->e.x, m->e.y + 0.5f, m->e.z, 0.9f, 0.9f + m->atk * 0.3f);
                if (m->atk >= 1.5f) {
                    m->alive = 0;
                    explode((int)floorf(m->e.x), (int)floorf(m->e.y + 0.5f), (int)floorf(m->e.z), 3, 0);
                    continue;
                }
            } else m->atk = 0;
        } else if (angry) { /* zombi */
            sp = 2.6f;
            if (d < 28) { wx = dx / d; wz = dz / d; }
            m->atk -= dt;
            if (d < 1.1f && fabsf(pl.y - m->e.y) < 1.6f && m->atk <= 0) {
                m->atk = 1; hurt(3);
                pl.vx += dx / d * 6; pl.vz += dz / d * 6; pl.vy = 4;
            }
        } else { /* barisci dolasma; vurulan hayvan kacar */
            m->atk = 0;
            m->timer -= dt;
            if (m->timer <= 0) {
                m->timer = 2 + rndf() * 4;
                if (rndf() < 0.6f) { float a = rndf() * 2 * PI; m->dx = cosf(a); m->dz = sinf(a); } else m->dx = m->dz = 0;
            }
            wx = m->dx; wz = m->dz;
            if (m->panic > 0 && !mob_hostile(m->type)) { wx = -dx / d; wz = -dz / d; sp = 2.8f; }
        }
        if (m->type == MOB_ZOMBIE && dayf > 0.6f && lit((int)m->e.x, (int)m->e.y + 1, (int)m->e.z)) { m->hp -= dt * 2; m->hurt = 0.1f; if (m->hp <= 0) m->alive = 0; }
        if (wx || wz) m->yaw = atan2f(-wx, -wz);
        float kk = clampf(8 * dt, 0, 1);
        m->e.vx += (wx * sp - m->e.vx) * kk;
        m->e.vz += (wz * sp - m->e.vz) * kk;
        int inw = in_water(m->e.x, m->e.y + 0.2f, m->e.z);
        float flx, flz;
        water_flow(m->e.x, m->e.y + 0.1f, m->e.z, &flx, &flz);
        m->e.vx += flx * 1.7f * kk; m->e.vz += flz * 1.7f * kk;
        m->e.vy -= (inw ? 4 : 26) * dt;
        if (inw) m->e.vy = fmaxf(m->e.vy, -1.5f) + 12 * dt;
        int bl = phys_move(&m->e, mob_hw(m->type), mob_h(m->type), dt);
        unstick(&m->e, mob_hw(m->type), mob_h(m->type));
        m->anim += sqrtf(m->e.vx * m->e.vx + m->e.vz * m->e.vz) * dt * 5.0f;
        if (m->type == MOB_SHEERHA) { /* SHEERHA yururken agir tank adimi + zincir sesi */
            float spd = sqrtf(m->e.vx * m->e.vx + m->e.vz * m->e.vz);
            if (spd > 0.4f && m->e.ground) {
                m->stepT -= dt;
                if (m->stepT <= 0) {
                    m->stepT = clampf(0.68f * 1.1f / spd, 0.45f, 0.8f); /* hizlandikca biraz siklasir ama hep agir kalir */
                    snd_at(SN_TANK, m->e.x, m->e.y + 0.3f, m->e.z, 1.0f, 0.92f + rndf() * 0.14f);
                }
            } else m->stepT = 0.1f;
        }
        if (bl && m->e.ground && (wx || wz)) m->e.vy = 7.5f;
        if (m->e.y < -10) m->alive = 0;
    }
}
/* ================= KARA SHEERHA: karanlik dunya boss'u ================= */
static float wrapa(float a) { while (a > PI) a -= 2 * PI; while (a < -PI) a += 2 * PI; return a; }
static float boss_dist(void) { float dx = pl.x - boss.x, dz = pl.z - boss.z; return sqrtf(dx * dx + dz * dz) + 0.001f; }
static void boss_turn(float tx, float tz, float rate, float dt) {
    float want = atan2f(-(tx - boss.x), -(tz - boss.z));
    float d = wrapa(want - boss.yaw), s = rate * dt;
    boss.yaw += clampf(d, -s, s);
}
static void boss_ground(float dt) { /* arenada duz; disarida en cok bir blok yukselir */
    float ax = boss.x - (boss.cx + .5f), az = boss.z - (boss.cz + .5f), fl;
    if (ax * ax + az * az < (ARENA_R + 3.0f) * (ARENA_R + 3.0f)) fl = (float)boss.cy;
    else {
        int xi = (int)floorf(boss.x), zi = (int)floorf(boss.z);
        fl = boss.y;
        if (xi >= 0 && zi >= 0 && xi < WX && zi < WZ && topy[xi + WX * zi] >= 0) fl = topy[xi + WX * zi] + 1.0f;
        if (fl > boss.y + 1.2f) fl = boss.y; /* yoldaki yuksek engeller ezilir */
    }
    boss.y += (fl - boss.y) * clampf(12 * dt, 0, 1);
}
static void boss_step_snd(float spd, float dt) {
    if (spd > 0.5f) {
        boss.stepT -= dt;
        if (boss.stepT <= 0) {
            boss.stepT = clampf(1.5f / spd, 0.22f, 0.9f);
            snd_at(SN_TANK, boss.x, boss.y + .3f, boss.z, 1.0f, 0.5f + rndf() * 0.08f);
            boss.shk = fmaxf(boss.shk, 0.08f);
        }
    } else boss.stepT = 0.1f;
    boss.wheel += spd * dt * 0.8f;
}
static void boss_move(float vx, float vz, float dt) {
    boss.x = clampf(boss.x + vx * dt, 3, WX - 3); boss.z = clampf(boss.z + vz * dt, 3, WZ - 3);
}
static void boss_smash(int maxn) { /* govdenin kapladigi bloklari ezer */
    int n = 0;
    int x0 = (int)floorf(boss.x - BOSS_R), x1 = (int)floorf(boss.x + BOSS_R);
    int z0 = (int)floorf(boss.z - BOSS_R), z1 = (int)floorf(boss.z + BOSS_R);
    int y0 = (int)floorf(boss.y + 0.1f), y1 = (int)floorf(boss.y + 2.9f);
    for (int y = y0; y <= y1 && n < maxn; y++)
        for (int z = z0; z <= z1 && n < maxn; z++)
            for (int x = x0; x <= x1 && n < maxn; x++) {
                float dx = x + .5f - boss.x, dz = z + .5f - boss.z;
                if (dx * dx + dz * dz > (BOSS_R + 0.5f) * (BOSS_R + 0.5f)) continue;
                u8 b = gb(x, y, z);
                if (b == AIR || unbreakable(b) || is_water(b) || b == FIRE) continue;
                if (n == 0) snd_at(mat_snd(b), x + .5f, y + .5f, z + .5f, 1.0f, 0.6f);
                spawn_particles(x, y, z, b);
                sb(x, y, z, AIR); n++;
            }
}
static void boss_push(void) { /* oyuncu bossun icine giremez */
    float dx = pl.x - boss.x, dz = pl.z - boss.z, d = sqrtf(dx * dx + dz * dz) + 0.001f;
    float lim = BOSS_R + 0.35f, h = 1.3f + 1.6f * boss.rise;
    if (d < lim && pl.y < boss.y + h && pl.y + 1.8f > boss.y) {
        pl.x = boss.x + dx / d * lim; pl.z = boss.z + dz / d * lim;
        float vn = pl.vx * dx / d + pl.vz * dz / d;
        if (vn < 0) { pl.vx -= vn * dx / d; pl.vz -= vn * dz / d; }
    }
}
/* nisan isini bossu (govde + kafa) buluyor mu */
static int boss_ray(float reach, float *dist) {
    if (cur_dim != 1 || !boss.on || boss.dead || boss.state == BS_DEAD) return 0;
    float dx, dy, dz; look_dir(&dx, &dy, &dz);
    float ex = pl.x, ey = pl.y + eyeH, ez = pl.z;
    float fx = -sinf(boss.yaw), fz = -cosf(boss.yaw), hzw = lerp(0.2f, 2.25f, boss.rise), bh = 1.3f + 1.6f * boss.rise;
    for (float t = 0.3f; t < reach; t += 0.15f) {
        float x = ex + dx * t, y = ey + dy * t, z = ez + dz * t;
        float bx = x - boss.x, bz = z - boss.z;
        if (bx * bx + bz * bz < (BOSS_R + 0.1f) * (BOSS_R + 0.1f) && y > boss.y && y < boss.y + bh) { *dist = t; return 1; }
        if (boss.rise > 0.1f) {
            float hx = x - (boss.x + fx * hzw), hz = z - (boss.z + fz * hzw);
            if (hx * hx + hz * hz < 1.0f && y > boss.y + 0.5f && y < boss.y + 2.4f) { *dist = t; return 1; }
        }
    }
    return 0;
}
static void boss_wake(void) {
    boss.state = BS_WAKE; boss.t = 0; boss.shk = 0.7f;
    snd(SN_RUMBLE, 1.0f, 0.8f);
    say("BIR SEY UYANIYOR...");
}
static void boss_blink(void) { /* isik hizinda oyuncunun onunde belirir */
    float fx = -sinf(yaw), fz = -cosf(yaw);
    boss.sx = boss.x; boss.sz = boss.z;
    boss.tx = pl.x + fx * 5.2f; boss.tz = pl.z + fz * 5.2f;
    boss.state = BS_BLINK; boss.t = 0; boss.heard = 0; boss.moved = 0;
    snd(SN_FUSE, 1.0f, 0.45f);
}
static void boss_start_roar(void) {
    boss.state = BS_ROAR; boss.t = 0; boss.atk = BA_NONE; boss.beamOn = 0;
    snd(SN_ROAR, 1.0f, 0.8f); boss.shk = 1.0f;
    boss_pillars_sb(1); /* arena sutunlari yanar */
    say("BOSS SAVASI!");
}
static void boss_cancel_fight(void) {
    boss.state = BS_LEAVE; boss.sleepy = 1; boss.atk = BA_NONE; boss.beamOn = 0; boss.hp = BOSS_HP;
    boss.phase2 = 0; boss.cool = 8; boss.vuln = 0;
    boss_pillars_sb(0);
    say("KARA SHEERHA GERI CEKILDI");
}
static void boss_die(void) {
    boss.state = BS_DEAD; boss.t = 0; boss.atk = BA_NONE; boss.beamOn = 0; boss.rear = 0;
    snd(SN_ROAR, 1.0f, 0.55f); snd(SN_RUMBLE, 1.0f, 0.7f); boss.shk = 1.0f;
    say("KARA SHEERHA YENILDI!");
}
static void boss_open_portal(void) { /* arena ortasinda eve donus portali: gercek cerceve bloklari */
    int cx = boss.cx, cz = boss.cz, y0 = boss.cy;
    sb(cx, y0 - 1, cz, BEDROCK); /* yenildi isareti */
    for (int x = -2; x <= 2; x++)
        for (int y = 0; y <= 4; y++) sb(cx + x, y0 + y, cz, (x == -2 || x == 2 || y == 4) ? FRAME : AIR);
}
/* oyuncunun sesi: uyurken ve uyanik beklerken bossu ceker */
static void boss_noise(float amt) {
    if (cur_dim != 1 || !boss.on || boss.dead) return;
    float d = boss_dist();
    if (boss.state == BS_SLEEP) {
        if (d < ALERT_R) boss.alert += amt * (1.0f - d / ALERT_R) * 1.4f;
    } else if (boss.state == BS_HUNT) {
        if (boss.cool <= 0 && amt >= 0.3f && d < ALERT_R + 8) { boss.heard += amt * (1.0f - 0.6f * d / (ALERT_R + 8)); boss.quiet = 0; }
    } else if (boss.state == BS_STARE) {
        if (amt >= 0.3f) boss.moved = 1;
    }
}
static void boss_blast(int cx, int cy, int cz) {
    if (cur_dim != 1 || !boss.on || boss.dead) return;
    float dx = boss.x - cx - .5f, dy = boss.y + 1.4f - cy - .5f, dz = boss.z - cz - .5f;
    if (dx * dx + dy * dy + dz * dz < 64.0f) boss_hit(20.0f);
}
static void boss_hit(float dmg) {
    if (!boss.on || boss.dead || cur_dim != 1) return;
    switch (boss.state) {
    case BS_SLEEP: boss.alert = 2.0f; return;                  /* vurulan kubbe uyanir */
    case BS_HUNT: case BS_STARE: boss_start_roar(); return;   /* hareket: savas baslar */
    case BS_FIGHT: break;
    default: return;
    }
    if (boss.vuln) dmg *= 1.5f;
    boss.hp -= dmg; boss.hurt = 0.18f;
    snd_at(SN_HIT, boss.x, boss.y + 1.2f, boss.z, 1.0f, 0.55f);
    if (boss.hp <= 0) { boss.hp = 0; boss_die(); return; }
    if (!boss.phase2 && boss.hp <= BOSS_HP * 0.5f) { /* ikinci evre: hizlanir */
        boss.phase2 = 1; boss.atk = BA_REST; boss.at = 0; boss.restLen = 1.6f; boss.beamOn = 0; boss.vuln = 0;
        snd(SN_ROAR, 1.0f, 1.15f); boss.shk = 1.0f;
        say("KARA SHEERHA OFKELENDI!");
    }
}
static float boss_rev_t(void) { return boss.phase2 ? 0.95f : 1.3f; }
static float boss_lock_t(void) { return boss_rev_t() - 0.55f; }
static void boss_pick_attack(float d) {
    int a = (d > 12.0f || (boss.last != BA_LASER && rndf() < 0.45f)) ? BA_LASER : BA_REV;
    if (boss.last == a && rndf() < 0.6f) a = (a == BA_LASER) ? BA_REV : BA_LASER;
    boss.last = a; boss.atk = a; boss.at = 0; boss.sub = 0; boss.hitDone = 0; boss.openM = 0; boss.beamOn = 0;
    boss.combo = boss.phase2 ? 1 : 0;
    boss.ltx = pl.x; boss.lty = pl.y + 1.0f; boss.ltz = pl.z; /* lazer hedefi oyuncunun bulundugu noktadan baslar */
    snd_at(SN_CHARGE, boss.x, boss.y + 1.2f, boss.z, 1.0f, a == BA_LASER ? 1.0f : 0.6f);
}
#define BEAM_FWD 3.05f
#define BEAM_Y 1.25f
static void boss_laser(float dt) {
    float aimT = boss.phase2 ? 0.9f : 1.15f, fireT = boss.phase2 ? 2.0f : 1.5f;
    boss.at += dt;
    /* Lazer oyuncuyu ANINDA degil, GECIKMELI takip eder: hedef nokta oyuncunun az onceki konumuna dogru
     * yavasca kayar. Sarj sirasinda hizli, ates ederken yavas -> oyuncu yana kosarak kacabilir. */
    float lag = boss.sub == 0 ? 6.0f : (boss.phase2 ? 1.5f : 1.1f); /* buyuk = hizli takip, kucuk = daha cok gecikme */
    float lk = clampf(lag * dt, 0, 1);
    boss.ltx += (pl.x - boss.ltx) * lk; boss.lty += (pl.y + 1.0f - boss.lty) * lk; boss.ltz += (pl.z - boss.ltz) * lk;
    boss_turn(boss.ltx, boss.ltz, boss.sub == 0 ? 4.0f : (boss.phase2 ? 1.1f : 0.75f), dt);
    if (boss.sub == 0) {
        boss.openM = clampf(boss.at / aimT, 0, 1);
        if (boss.at >= aimT) { boss.sub = 1; boss.at = 0; boss.lsnd = 0; }
        return;
    }
    boss.openM = 1;
    float fx = -sinf(boss.yaw), fz = -cosf(boss.yaw);
    float mx = boss.x + fx * BEAM_FWD, my = boss.y + BEAM_Y, mz = boss.z + fz * BEAM_FWD;
    float tx = boss.ltx - mx, ty = boss.lty - my, tz = boss.ltz - mz, hd = sqrtf(tx * tx + tz * tz) + 0.01f;
    float wp = clampf(atan2f(ty, hd), -0.7f, 0.4f);
    boss.aimP += clampf(wp - boss.aimP, -0.7f * dt, 0.7f * dt);
    float cp = cosf(boss.aimP), sp = sinf(boss.aimP), dx = fx * cp, dy = sp, dz = fz * cp, L = 0;
    int hit = 0, hx = 0, hy = 0, hz = 0;
    for (; L < 46.0f; L += 0.5f) { /* isin ilk dolu bloga kadar gider: blok arkasina sigin */
        float px = mx + dx * L, py = my + dy * L, pz = mz + dz * L;
        int bx = (int)floorf(px), by = (int)floorf(py), bz = (int)floorf(pz);
        if (py < 0) break;
        if (solid_b(gb(bx, by, bz))) { hit = 1; hx = bx; hy = by; hz = bz; break; }
    }
    boss.beamLen = L; boss.beamHit = hit; boss.beamOn = 1;
    float qx = pl.x - mx, qy = pl.y + 0.9f - my, qz = pl.z - mz;
    float t = clampf(qx * dx + qy * dy + qz * dz, 0, L);
    qx -= dx * t; qy -= dy * t; qz -= dz * t;
    if (qx * qx + qy * qy + qz * qz < 0.72f) hurt(boss.phase2 ? 4.0f : 3.0f);
    if (hit && boss.burnT <= 0) { /* isin vurdugu blogu eritir (arena zemini haric) */
        u8 b = gb(hx, hy, hz);
        if (!unbreakable(b) && hy >= boss.cy) { spawn_particles(hx, hy, hz, b); sb(hx, hy, hz, AIR); }
        boss.burnT = 0.35f;
    }
    boss.lsnd -= dt;
    if (boss.lsnd <= 0) { boss.lsnd = 0.8f; snd_at(SN_LASER, mx, my, mz, 1.0f, 1.0f); }
    boss.shk = fmaxf(boss.shk, 0.12f);
    if (boss.at >= fireT) { boss.beamOn = 0; boss.openM = 0; boss.atk = BA_REST; boss.at = 0; boss.restLen = 1.0f; boss.vuln = 0; }
}
static void boss_rev(float dt) { /* hucum oncesi: geri cekilir, tekerler doner, yol yere isaretlenir */
    float revT = boss_rev_t(), lockAt = boss_lock_t();
    boss.at += dt; boss.wheel += dt * 25; boss.shk = fmaxf(boss.shk, 0.15f);
    if (boss.at < lockAt) {
        float dx = pl.x - boss.x, dz = pl.z - boss.z, d = sqrtf(dx * dx + dz * dz) + 0.001f;
        boss_turn(pl.x, pl.z, 5.0f, dt);
        boss_move(-dx / d * 1.2f, -dz / d * 1.2f, dt);
        boss.dirx = dx / d; boss.dirz = dz / d; boss.rushTot = clampf(d + 16.0f, 20.0f, 44.0f);
    } else boss_turn(boss.x + boss.dirx * 10, boss.z + boss.dirz * 10, 9.0f, dt);
    if ((int)(boss.at / 0.25f) != (int)((boss.at - dt) / 0.25f)) snd_at(SN_TANK, boss.x, boss.y + .3f, boss.z, 1.0f, 0.45f);
    if (boss.at >= revT) {
        boss.atk = BA_RUSH; boss.at = 0; boss.rushLeft = boss.rushTot; boss.hitDone = 0;
        boss.yaw = atan2f(-boss.dirx, -boss.dirz);
        snd(SN_ROAR, 0.7f, 1.3f);
    }
}
static void boss_rush(float dt) { /* sarjli hucum: yoldaki her seyi ezer, oyuncunun uzerinden gecer */
    float spd = boss.phase2 ? 22.0f : 18.0f, step = spd * dt;
    if (step > boss.rushLeft) step = boss.rushLeft;
    float ox = boss.x, oz = boss.z;
    boss.x = clampf(boss.x + boss.dirx * step, 3, WX - 3); boss.z = clampf(boss.z + boss.dirz * step, 3, WZ - 3);
    boss.rushLeft -= step;
    if (fabsf(boss.x - ox) + fabsf(boss.z - oz) < step * 0.5f) boss.rushLeft = 0; /* dunya kenarina carpti */
    boss.wheel += dt * 40; boss.shk = fmaxf(boss.shk, 0.4f);
    boss_step_snd(spd, dt);
    float dx = pl.x - boss.x, dz = pl.z - boss.z, d = sqrtf(dx * dx + dz * dz);
    if (!boss.hitDone && d < BOSS_R + 0.6f && fabsf(pl.y - boss.y) < 3.0f) {
        boss.hitDone = 1; hurt(boss.phase2 ? 10.0f : 8.0f);
        float sx = -boss.dirz, sz = boss.dirx, side = (dx * sx + dz * sz) >= 0 ? 1.0f : -1.0f;
        pl.vx = boss.dirx * 10 + sx * side * 8; pl.vz = boss.dirz * 10 + sz * side * 8; pl.vy = 9.0f; pl.ground = 0;
        snd(SN_HIT, 1.0f, 0.5f);
    }
    boss_smash(40);
    if (boss.rushLeft <= 0.01f) {
        if (boss.phase2 && boss.combo > 0) { boss.combo = 0; boss.atk = BA_REV; boss.at = 0; boss.hitDone = 0; }
        else {
            boss.atk = BA_REST; boss.at = 0; boss.restLen = boss.phase2 ? 1.4f : 2.0f; boss.vuln = 1; /* yorgun: daha cok hasar */
            snd_at(SN_GROAN, boss.x, boss.y + 1.0f, boss.z, 1.0f, 0.4f);
        }
    }
}
static void boss_update(float dt) {
    if (cur_dim != 1 || !boss.on) { boss.light = fmaxf(0, boss.light - dt); boss.shake = 0; return; }
    if (boss.hurt > 0) boss.hurt -= dt;
    if (boss.burnT > 0) boss.burnT -= dt;
    if (boss.bump > 0) boss.bump -= dt;
    if (boss.cool > 0) boss.cool -= dt;
    boss.shk = fmaxf(0, boss.shk - dt * 1.3f);
    float dc = sqrtf((pl.x - boss.cx - .5f) * (pl.x - boss.cx - .5f) + (pl.z - boss.cz - .5f) * (pl.z - boss.cz - .5f));
    float want = (boss.state >= BS_ROAR || boss.dead) && dc < ARENA_R + 14 ? 1.0f : 0.0f;
    boss.light += clampf(want - boss.light, -dt * 0.5f, dt * 0.45f);
    float bd = boss_dist();
    boss.shake = boss.shk * clampf(1.0f - bd / 36.0f, 0, 1);
    if (boss.dead) { /* yenildi: arena ortasindaki portal */
        if (fin.stage >= 2) return; /* portal patladi */
        int cx = boss.cx, cz = boss.cz;
        int inside = pl.x > cx - 1 && pl.x < cx + 2 && pl.z > cz - 0.3f && pl.z < cz + 1.3f && pl.y > boss.cy - 0.6f && pl.y < boss.cy + 4;
        if (!inside) { zp_latch = 0; zp_t = fmaxf(0, zp_t - dt * 2); }
        else if (!zp_latch) {
            if (zp_t == 0) snd(SN_PORTAL, 1.0f, 0.9f);
            zp_t += dt;
            if (zp_t >= 1.6f) { travel(); zp_t = 0; zp_latch = 1; }
        }
        return;
    }
    switch (boss.state) {
    case BS_SLEEP:
        boss.rise = 0; boss.alert = fmaxf(0, boss.alert - dt * 0.2f);
        boss.snore -= dt;
        if (boss.snore <= 0) { boss.snore = 6 + rndf() * 4; snd_at(SN_GROAN, boss.x, boss.y + 0.8f, boss.z, 0.9f, 0.32f); }
        if (!boss.told && bd < 24) { boss.told = 1; say("KARANLIKTA BIR SEY HORLUYOR..."); }
        boss_push();
        if (boss.alert >= 1.0f) boss_wake();
        break;
    case BS_WAKE:
        boss.t += dt; boss.rise = clampf(boss.t / 3.6f, 0, 1);
        boss.shk = fmaxf(boss.shk, 0.1f + 0.35f * (1 - boss.rise));
        if ((int)(boss.t / 0.3f) != (int)((boss.t - dt) / 0.3f))
            spawn_particles((int)boss.x + (int)(rnd() % 5) - 2, boss.cy - 1, (int)boss.z + (int)(rnd() % 5) - 2, DARKROCK);
        boss_push();
        if (boss.t >= 3.6f) {
            snd(SN_ROAR, 0.8f, 0.9f);
            boss.state = BS_HUNT; boss.t = 0; boss.heard = 0; boss.quiet = 0; boss.wander = 0; boss.cool = 2.0f;
        }
        break;
    case BS_HUNT: { /* uyanik: arenada dolasir, dinler */
        boss.rise = 1; boss.quiet += dt; boss.heard = fmaxf(0, boss.heard - dt * 0.15f);
        boss.wander -= dt;
        if (boss.wander <= 0) {
            boss.wander = 2 + rndf() * 3;
            float a = rndf() * 2 * PI, r = rndf() * ARENA_R * 0.6f;
            boss.tx = boss.cx + .5f + cosf(a) * r; boss.tz = boss.cz + .5f + sinf(a) * r;
        }
        float dx = boss.tx - boss.x, dz = boss.tz - boss.z, d = sqrtf(dx * dx + dz * dz), spd = 0;
        if (d > 1.0f) { boss_turn(boss.tx, boss.tz, 1.6f, dt); spd = 1.5f; boss_move(-sinf(boss.yaw) * spd, -cosf(boss.yaw) * spd, dt); }
        boss_step_snd(spd, dt); boss_ground(dt); boss_smash(6); boss_push();
        if (boss.cool <= 0 && boss.heard >= 0.6f) boss_blink();
        else if (boss.quiet > 40.0f) { boss.state = BS_LEAVE; boss.sleepy = 1; }
        break; }
    case BS_BLINK: { /* cok hizli: 0.3 sn'de oyuncunun onune */
        boss.t += dt;
        float u = clampf(boss.t / 0.3f, 0, 1), e = u * u * (3 - 2 * u);
        boss.x = lerp(boss.sx, boss.tx, e); boss.z = lerp(boss.sz, boss.tz, e);
        boss_turn(pl.x, pl.z, 20.0f, dt); boss_ground(dt); boss_smash(30);
        if (boss.t >= 0.3f) {
            boss.state = BS_STARE; boss.t = 0; boss.moved = 0;
            snd_at(SN_GROAN, boss.x, boss.y + 1.0f, boss.z, 1.0f, 0.4f);
            say("KIMILDAMA...");
        }
        break; }
    case BS_STARE: { /* sadece bakar; kimildarsan savas, kimildamazsan ilgisini kaybeder */
        boss.t += dt; boss_turn(pl.x, pl.z, 10.0f, dt); boss_ground(dt); boss_push();
        float spd = sqrtf(pl.vx * pl.vx + pl.vz * pl.vz);
        if (boss.t > 0.9f && (spd > 0.9f || !pl.ground || boss.moved)) boss_start_roar();
        else if (boss.t > 7.5f) { boss.state = BS_LEAVE; boss.sleepy = 0; boss.cool = 6.0f; say("ILGISINI KAYBETTI..."); }
        break; }
    case BS_LEAVE: { /* arenanin ortasina doner */
        float tx = boss.cx + .5f, tz = boss.cz + .5f, dx = tx - boss.x, dz = tz - boss.z, d = sqrtf(dx * dx + dz * dz) + 0.001f;
        float spd = d > 1.5f ? 7.0f : 0.0f;
        boss_turn(tx, tz, 4.0f, dt); boss_move(dx / d * spd, dz / d * spd, dt);
        boss_step_snd(spd, dt); boss_ground(dt); boss_smash(8); boss_push();
        if (d <= 1.5f) {
            if (boss.sleepy) { boss.state = BS_SETTLE; boss.t = 0; }
            else { boss.state = BS_HUNT; boss.heard = 0; boss.quiet = 0; boss.wander = 0; }
        }
        break; }
    case BS_SETTLE: /* tekrar uykuya dalar */
        boss.rise = clampf(boss.rise - dt / 2.5f, 0, 1); boss_ground(dt); boss_push();
        if (boss.rise <= 0) { boss.state = BS_SLEEP; boss.alert = 0; boss.yaw = PI; }
        break;
    case BS_ROAR:
        boss.t += dt; boss.rear = sinf(PI * clampf(boss.t / 2.6f, 0, 1));
        boss.shk = fmaxf(boss.shk, 0.7f);
        boss_turn(pl.x, pl.z, 4.0f, dt); boss_ground(dt); boss_push();
        if (boss.t >= 2.6f) { boss.state = BS_FIGHT; boss.atk = BA_NONE; boss.cool = 1.2f; boss.rear = 0; boss.far = 0; }
        break;
    case BS_FIGHT: {
        boss.rise = 1;
        float spd = 0;
        if (dc > ARENA_R + 22) { boss.far += dt; if (boss.far > 6.0f) { boss_cancel_fight(); break; } } else boss.far = 0;
        if (boss.atk == BA_NONE) {
            boss_turn(pl.x, pl.z, boss.phase2 ? 3.6f : 2.8f, dt);
            float dx = (pl.x - boss.x) / bd, dz = (pl.z - boss.z) / bd;
            float want2 = bd > 8.5f ? 1.0f : (bd < 4.5f ? -0.6f : 0.0f);
            spd = (boss.phase2 ? 4.6f : 3.6f) * want2;
            boss_move(dx * spd, dz * spd, dt);
            if (boss.cool <= 0) boss_pick_attack(bd);
            if (bd < BOSS_R + 1.0f && boss.bump <= 0 && fabsf(pl.y - boss.y) < 2.5f) { /* yaklasana toslar */
                boss.bump = 1.3f; hurt(4.0f);
                pl.vx += dx * 9; pl.vz += dz * 9; pl.vy = 5.0f;
                snd_at(SN_HIT, boss.x, boss.y + 1.0f, boss.z, 1.0f, 0.6f);
            }
        } else if (boss.atk == BA_LASER) boss_laser(dt);
        else if (boss.atk == BA_REV) boss_rev(dt);
        else if (boss.atk == BA_RUSH) boss_rush(dt);
        else { /* BA_REST: durup soluklanir */
            boss.at += dt;
            if (boss.at >= boss.restLen) {
                boss.atk = BA_NONE; boss.vuln = 0;
                boss.cool = boss.phase2 ? 1.0f + rndf() * 0.8f : 1.6f + rndf() * 1.2f;
            }
        }
        if (boss.atk != BA_RUSH) { boss_step_snd(spd, dt); boss_smash(14); boss_push(); }
        boss_ground(dt);
        break; }
    case BS_DEAD:
        boss.t += dt; boss.shk = fmaxf(boss.shk, 0.6f);
        if ((int)(boss.t / 0.12f) != (int)((boss.t - dt) / 0.12f))
            spawn_particles((int)boss.x + (int)(rnd() % 5) - 2, (int)boss.y + (int)(rnd() % 3), (int)boss.z + (int)(rnd() % 5) - 2, DARKROCK);
        if (boss.t >= 4.5f) {
            boss.dead = 1;
            snd_at(SN_BOOM, boss.x, boss.y + 1.0f, boss.z, 1.0f, 0.7f);
            if (mode == 1) {
                for (int i = 0; i < 5; i++) spawn_item(INGOT_I, boss.x, boss.y + 1.5f, boss.z, rndf() * 4 - 2, 5, rndf() * 4 - 2, 0.5f);
                for (int i = 0; i < 3; i++) spawn_item(drop_of(DIAMOND), boss.x, boss.y + 1.5f, boss.z, rndf() * 4 - 2, 5, rndf() * 4 - 2, 0.5f);
            }
            boss_open_portal();
            say("PORTAL ACILDI! GIR VE EVE DON");
        }
        break;
    }
}

/* ================= FINAL =================
 * 1) Boss yenilince arena portalina KEYCORE (anahtar cekirdegi) atilir:
 *    1. cekirdek -> ekran sallanir, portal bozulur (parazit yapar, yine de girilebilir)
 *    2. cekirdek -> portal patlar, ekran sallanir, dunya KENARLARDAN baslayarak merkeze dogru yok olur (sonunda ortada kacacak yer kalmaz),
 *                   oyuncu asagi duser ve VOID boyutuna gecer
 * 2) VOID: parca parca yuzen adalar. Bir sure sonra KARA SEYTAN (dev kafa + iki el) gelir. */
static void fin_remove_portal(void) {
    int cx = boss.cx, cz = boss.cz, y0 = boss.cy;
    for (int x = -2; x <= 2; x++)
        for (int y = 0; y <= 4; y++) sb(cx + x, y0 + y, cz, AIR);
    for (int i = 0; i < 24; i++) spawn_particles(cx - 2 + (int)(rnd() % 5), y0 + (int)(rnd() % 5), cz, FRAME);
}
/* arena merkezinden dunyanin en uzak kosesine uzaklik: yikilis buradan (kenarlardan) baslar */
static float collapse_rmax(void) {
    float cxp = boss.cx + 0.5f, czp = boss.cz + 0.5f, m = 0;
    for (int i = 0; i < 4; i++) {
        float x = (i & 1) ? (float)WX : 0.0f, z = (i & 2) ? (float)WZ : 0.0f;
        float dx = x - cxp, dz = z - czp, d = sqrtf(dx * dx + dz * dz);
        if (d > m) m = d;
    }
    return m + 4.0f;
}
static void finale_core(void) {
    if (fin.stage == 0) { /* 1. cekirdek: portal bozulur */
        fin.stage = 1; fin.cd = 2.4f; fin.glitch = 0.6f; fin.shake = 1.0f; fin.rumbleT = 1.5f;
        snd(SN_RUMBLE, 1.0f, 0.8f); snd(SN_ROAR, 0.7f, 1.6f); snd(SN_FUSE, 1.0f, 0.4f);
        say("PORTAL BOZULUYOR...");
    } else if (fin.stage == 1) { /* 2. cekirdek: portal patlar, dunya yikilir */
        fin.stage = 2; fin.t = 0; fin.fallT = 0; fin.cd = 99.0f; fin.flash = 1.0f; fin.shake = 1.0f; fin.rumbleT = 0; fin.glitch = 0; fin.told = 0;
        fin.rmax = collapse_rmax(); fin.ringR = fin.rmax;
        flying = 0;
        fin_remove_portal();
        snd(SN_BOOM, 1.0f, 0.55f); snd(SN_BOOM, 1.0f, 0.85f); snd(SN_ROAR, 1.0f, 0.5f);
        float dx = pl.x - (boss.cx + .5f), dz = pl.z - (boss.cz + .5f), d = sqrtf(dx * dx + dz * dz) + 0.001f;
        if (d < 14.0f) { float k = 1.0f - d / 14.0f; pl.vx += dx / d * 14.0f * k; pl.vz += dz / d * 14.0f * k; pl.vy += 6.0f * k; pl.ground = 0; }
        say("DUNYA KENARLARDAN YOK OLUYOR!");
    }
}
/* rin < mesafe <= rout halkasindaki butun sutunlari siler: arena merkezine uzak olan (kenarlar) once gider,
 * halka disaridan ice dogru kuculur. Kenar duzensiz kemirilir (sutun basina kucuk sapma). */
static void fin_collapse_in(float rin, float rout) {
    float cxp = boss.cx + 0.5f, czp = boss.cz + 0.5f;
    int n = 0;
    for (int z = 0; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            float dx = x + .5f - cxp, dz = z + .5f - czp;
            float d = sqrtf(dx * dx + dz * dz) + (float)(hsh(x, 7, z) % 100) * 0.03f; /* 0..3 blok sapma */
            if (d <= rin || d > rout) continue;
            float px = x + .5f - pl.x, pz = z + .5f - pl.z, pd = px * px + pz * pz;
            int top = topy[x + WX * z];
            if (top >= 0 && pd < 40.0f * 40.0f && (n++ % 4) == 0) spawn_particles(x, top, z, gb(x, top, z));
            for (int y = 0; y < WY; y++) world[IDX(x, y, z)] = AIR;
            update_top(x, z);
            mark_box(x - 1, 0, z - 1, x + 1, WY - 1, z + 1, pd < 36.0f * 36.0f);
        }
}
static void void_land(void) { /* VOID'e ilk inis: agir carpma */
    snd(SN_BOOM, 1.0f, 0.65f); snd(SN_RUMBLE, 0.9f, 0.7f);
    fin.shake = 1.0f;
    for (int i = 0; i < 14; i++) spawn_particles((int)floorf(pl.x) + (int)(rnd() % 5) - 2, (int)floorf(pl.y) - 1, (int)floorf(pl.z) + (int)(rnd() % 5) - 2, DARKROCK);
    if (mode == 1 && hp > 1.0f) hurt(fminf(6.0f, hp - 1.0f)); /* olumcul degil ama hissedilir */
    say("SERT INIS...");
}
static void enter_void(void) {
    void_done = 1; fin.stage = 0; fin.t = 0; fin.fallT = 0; fin.softland = 1; fin.cd = 0;
    fall_land_all();
    gen_void();
    cur_dim = 3; world = worlds[1];
    for (int z = 0; z < WZ; z++) for (int x = 0; x < WX; x++) update_top(x, z);
    reset_entities(); rebuild_all(); sim_rescan();
    boss.on = 0;
    memset(&dev, 0, sizeof(dev)); void_t = 0;
    pl.x = VOID_X + 0.5f + (rndf() - 0.5f) * 6.0f; pl.z = VOID_Z + 0.5f + (rndf() - 0.5f) * 6.0f; pl.y = VOID_Y + 26.0f;
    pl.vx = pl.vz = 0; pl.vy = -3.0f; pl.ground = 0;
    yaw = PI; pitch = 0.15f;
    flying = 0; zp_latch = 1; zp_t = 0; portal_latch = 1; portal_t = 0;
    fade_in = 1.0f; fin.shake = 0.5f;
    snd(SN_PORTAL, 1.0f, 0.5f);
    say("VOID...");
}

/* ---- KARA SEYTAN: yalnizca dev bir kafa ve iki el ---- */
#define DEVIL_HANDS_T 8.0f   /* eller ilk 8 sn'de karanliktan yukselir */
#define DEVIL_HEAD_T 9.0f    /* kafa 9. sn'de, ellerden SONRA yukselmeye baslar (10 sn surer) */
static void devil_rest(int h, float *ox, float *oy, float *oz) {
    float side = h ? 1.0f : -1.0f, w = dev.yaw;
    float fx = -sinf(w), fz = -cosf(w), rx = cosf(w), rz = -sinf(w);
    float hr = sm(clampf(dev.t / DEVIL_HANDS_T, 0.0f, 1.0f));
    *ox = dev.x + rx * side * 36.0f + fx * 16.0f;
    *oy = VOID_Y + 28.0f + sinf(gt * 0.4f) * 2.0f - (1.0f - hr) * 90.0f - 17.0f + sinf(gt * 0.9f + h * 2.1f) * 2.5f;
    *oz = dev.z + rz * side * 36.0f + fz * 16.0f;
}
static float devil_ground(float x, float z) {
    int bx = (int)floorf(x), bz = (int)floorf(z);
    for (int y = (int)floorf(pl.y) + 12; y >= 0; y--)
        if (inb(bx, y, bz) && solid_b(gb(bx, y, bz))) return y + 1.0f;
    return pl.y - 6.0f;
}
static void devil_start(int resumed) {
    memset(&dev, 0, sizeof(dev));
    dev.on = 1; dev.started = 1; dev.told = 1; dev.hp = DEVIL_HP;
    dev.t = resumed ? 30.0f : 0.0f; dev.rise = resumed ? 1.0f : 0.0f; dev.rr = resumed; dev.tcool = (float)resumed;
    dev.cool = resumed ? 3.0f : 5.0f;
    dev.x = pl.x; dev.z = pl.z + (resumed ? 70.0f : 105.0f); dev.y = VOID_Y + 28.0f - (resumed ? 0.0f : 90.0f);
    dev.yaw = 0;
    dev.hx = dev.x; dev.hy = dev.y; dev.hz = dev.z; dev.hyaw = dev.yaw; dev.hcool = resumed ? 9.0f : 11.0f;
    for (int i = 0; i < 2; i++) devil_rest(i, &dev.h[i][0], &dev.h[i][1], &dev.h[i][2]);
    if (!resumed) { snd(SN_ROAR, 1.0f, 0.4f); snd(SN_RUMBLE, 1.0f, 0.5f); say("KARA SEYTAN GELIYOR..."); }
}
static void devil_impact(void) { /* el yere iner: hasar, sarsinti ve ada kirilir */
    float x = dev.ax, z = dev.az, gy = dev.gy;
    snd(SN_BOOM, 1.0f, 0.6f); snd(SN_RUMBLE, 0.8f, 1.1f);
    fin.shake = 1.0f; dev.roar = 1.0f;
    float dx = pl.x - x, dz = pl.z - z, d = sqrtf(dx * dx + dz * dz) + 0.001f;
    if (d < 4.8f && fabsf(pl.y - gy) < 5.0f) {
        hurt(7.0f);
        pl.vx = dx / d * 12.0f; pl.vz = dz / d * 12.0f; pl.vy = 9.0f; pl.ground = 0;
    }
    int cx = (int)floorf(x), cy = (int)floorf(gy) - 1, cz = (int)floorf(z);
    for (int ddy = -3; ddy <= 3; ddy++)
        for (int ddz = -3; ddz <= 3; ddz++)
            for (int ddx = -3; ddx <= 3; ddx++) {
                if (ddx * ddx + ddy * ddy + ddz * ddz > 10) continue;
                u8 b = gb(cx + ddx, cy + ddy, cz + ddz);
                if (b == AIR || unbreakable(b)) continue;
                if (((ddx + ddy + ddz) & 3) == 0) spawn_particles(cx + ddx, cy + ddy, cz + ddz, b);
                sb(cx + ddx, cy + ddy, cz + ddz, AIR);
            }
}
static void devil_die(void) {
    dev.dead = 1; dev.deadT = 0; dev.atk = 0; dev.roar = 1.0f; dev.boost = 0;
    snd(SN_ROAR, 1.0f, 0.35f); snd(SN_BOOM, 1.0f, 0.5f); snd(SN_RUMBLE, 1.0f, 0.4f);
    fin.shake = 1.0f;
    say("KARA SEYTAN YENILDI!");
}
static void devil_hit(int h, float dmg) {
    if (!dev.on || dev.dead || dev.rise < 1.0f) return;
    float px, py, pz;
    if (h == 2) { /* kafa */
        if (dev.hs == HS_FLY) { /* zamaninda vurus: kafa geri sarsilir */
            dev.hs = HS_STUN; dev.ht = 0; dev.hroar = 1; dev.sx = dev.hx; dev.sy = dev.hy; dev.sz = dev.hz;
            float fx = -sinf(dev.hyaw), fz = -cosf(dev.hyaw);
            dev.tx = pl.x - fx * (HEAD_FRONT + 5.0f); dev.ty = pl.y + eyeH + HEAD_DROP - 1.5f; dev.tz = pl.z - fz * (HEAD_FRONT + 5.0f);
            fin.shake = 1.0f; snd(SN_BOOM, 1.0f, 1.2f); snd(SN_ROAR, 0.8f, 1.5f);
            say("SERSEMLEDI! SIMDI VUR!");
        } else if (dev.hs == HS_STUN) dmg *= 0.75f;
        else return;
        float fx = -sinf(dev.hyaw), fz = -cosf(dev.hyaw);
        px = dev.hx + fx * HEAD_FRONT; py = dev.hy - 4.0f; pz = dev.hz + fz * HEAD_FRONT;
    } else {
        int weak = dev.atk == 3 && dev.hand == h && dev.at <= 3.2f;  /* yere inip yatan el en savunmasiz */
        if (!weak) dmg *= 0.5f;
        px = dev.h[h][0]; py = dev.h[h][1] + 2.0f; pz = dev.h[h][2];
    }
    dev.hp -= dmg; dev.hurt = 0.2f; dev.hhand = h;
    snd(SN_HIT, 1.0f, 0.5f); snd(SN_HIT, 0.8f, 0.9f);
    for (int i = 0; i < 4; i++)
        spawn_particles((int)floorf(px) + (int)(rnd() % 7) - 3, (int)floorf(py), (int)floorf(pz) + (int)(rnd() % 7) - 3, DARKROCK);
    if (dev.hp <= 0) { dev.hp = 0; devil_die(); return; }
    if (!dev.phase2 && dev.hp <= DEVIL_HP * 0.5f) { /* ikinci evre: biraz hizlanir */
        dev.phase2 = 1; dev.roar = 1.0f; fin.shake = 1.0f;
        snd(SN_ROAR, 1.0f, 0.5f);
        say("KARA SEYTAN OFKELENDI!");
    }
}
/* isin - yon yaw'ina gore donmus kutu; carparsa *t = giris mesafesi (en cok tmax) */
static int devil_box_ray(float cx, float cy, float cz, float w, const float *lo, const float *hi, float tmax, float *t) {
    float dx, dy, dz; look_dir(&dx, &dy, &dz);
    float rx = cosf(w), rz = -sinf(w), fx = -sinf(w), fz = -cosf(w);
    float ox = pl.x - cx, oy = pl.y + eyeH - cy, oz = pl.z - cz;
    float o[3] = { ox * rx + oz * rz, oy, ox * fx + oz * fz };
    float d[3] = { dx * rx + dz * rz, dy, dx * fx + dz * fz };
    float t0 = 0, t1 = tmax;
    for (int i = 0; i < 3; i++) {
        if (fabsf(d[i]) < 1e-6f) { if (o[i] < lo[i] || o[i] > hi[i]) return 0; continue; }
        float a = (lo[i] - o[i]) / d[i], b = (hi[i] - o[i]) / d[i];
        if (a > b) { float s_ = a; a = b; b = s_; }
        if (a > t0) t0 = a;
        if (b < t1) t1 = b;
        if (t0 > t1) return 0;
    }
    *t = t0;
    return 1;
}
/* nisan isini ellerin ve (saldirirken/sersemken) kafanin kutusuna atar; en yakinini verir: 0,1 = el, 2 = kafa */
static int devil_ray(float reach, float *dist, int *which) {
    if (cur_dim != 3 || !dev.on || dev.dead || dev.rise < 1.0f) return 0;
    static const float lo[3] = {-7.5f, -3.0f, -18.0f}, hi[3] = {7.5f, 2.7f, 22.5f};
    static const float hlo[3] = {-13.5f, -17.0f, -11.0f}, hhi[3] = {13.5f, 17.0f, HEAD_FRONT + 0.5f};
    int best = 0; float bt = reach, t;
    for (int h = 0; h < 2; h++)
        if (devil_box_ray(dev.h[h][0], dev.h[h][1], dev.h[h][2], dev.yaw, lo, hi, bt, &t)) { bt = t; best = 1; *which = h; }
    if ((dev.hs == HS_FLY || dev.hs == HS_STUN) &&
        devil_box_ray(dev.hx, dev.hy, dev.hz, dev.hyaw, hlo, hhi, best ? bt : HEAD_REACH, &t)) { bt = t; best = 1; *which = 2; }
    if (best) *dist = bt;
    return best;
}
static void devil_dying(float dt) { /* yenilen Seytan karanliga gomulur, sonra yeryuzune doneriz */
    dev.deadT += dt;
    if (dev.hurt > 0) dev.hurt -= dt;
    fin.shake = fmaxf(fin.shake, 0.45f);
    dev.roar = fmaxf(0.0f, 1.0f - dev.deadT * 0.25f);
    dev.y -= (3.0f + dev.deadT * 3.0f) * dt;
    dev.hy -= (3.0f + dev.deadT * 3.0f) * dt;
    for (int i = 0; i < 2; i++) dev.h[i][1] -= (5.0f + dev.deadT * 4.0f) * dt;
    if (dev.deadT > 6.5f) { /* beyaz isik: yeryuzune don */
        fin.flash = 1.0f;
        respawn();
        portal_latch = 1; portal_t = 0; zp_latch = 1; zp_t = 0; fin.shake = 0;
        snd(SN_PORTAL, 1.0f, 1.0f);
        say("YERYUZUNE DONDUN");
    }
}
static void devil_head_lock(void) { /* hedef: oyuncunun gozu agzin tam icinde kalsin */
    float dx = pl.x - dev.hx, dz = pl.z - dev.hz, d = sqrtf(dx * dx + dz * dz) + 0.001f;
    dx /= d; dz /= d;
    dev.tx = pl.x - dx * (HEAD_FRONT - 1.0f); dev.ty = pl.y + eyeH + HEAD_DROP; dev.tz = pl.z - dz * (HEAD_FRONT - 1.0f);
    dev.hyaw = atan2f(-dx, -dz);
}
static void devil_bite(void) {
    float fx = -sinf(dev.hyaw), fz = -cosf(dev.hyaw);
    float mx = dev.hx + fx * (HEAD_FRONT - 1.0f), my = dev.hy - HEAD_DROP, mz = dev.hz + fz * (HEAD_FRONT - 1.0f);
    float dx = pl.x - mx, dz = pl.z - mz;
    snd(SN_BOOM, 0.9f, 0.8f); snd(SN_BURP, 1.0f, 0.4f); fin.shake = 1.0f; dev.roar = 0.7f;
    if (dx * dx + dz * dz < 6.5f * 6.5f && fabsf(pl.y + eyeH - my) < 7.0f) { /* yakalandin */
        hurt(10.0f);
        pl.vx = fx * 9.0f; pl.vz = fz * 9.0f; pl.vy = 8.0f; pl.ground = 0;
        say("SEYTAN SENI ISIRDI!");
    }
}
static void devil_head_update(float dt, float sk) {
    if (dev.hs == HS_IDLE) { /* eski yerinde */
        dev.hx = dev.x; dev.hy = dev.y; dev.hz = dev.z; dev.hyaw = dev.yaw;
        if (dev.rise < 1.0f) return;
        if (dev.hcool > 0) dev.hcool -= dt * sk;
        if (dev.hcool <= 0 && dev.atk == 0) { /* eller bosta: kafa sarj olmaya baslar */
            dev.hs = HS_CHARGE; dev.ht = 0;
            snd(SN_CHARGE, 1.0f, 0.35f); snd(SN_RUMBLE, 1.0f, 0.7f);
            say("KAFA SALDIRISI! YAKLASINCA VUR!");
        }
        return;
    }
    dev.ht += dt;
    if (dev.hs == HS_CHARGE) { /* geri cekilip titrer */
        float k = clampf(dev.ht * sk / HEAD_CHARGE_T, 0, 1);
        float dx = pl.x - dev.x, dz = pl.z - dev.z, d = sqrtf(dx * dx + dz * dz) + 0.001f;
        dx /= d; dz /= d;
        dev.hyaw = atan2f(-dx, -dz);
        dev.hx = dev.x - dx * 8.0f * sm(k) + sinf(gt * 55.0f) * 1.2f * k;
        dev.hy = dev.y + sinf(gt * 47.0f) * 0.9f * k;
        dev.hz = dev.z - dz * 8.0f * sm(k) + sinf(gt * 41.0f) * 0.6f * k;
        fin.shake = fmaxf(fin.shake, 0.35f * k);
        if (k >= 1.0f) { dev.hs = HS_FLY; dev.ht = 0; devil_head_lock(); snd(SN_ROAR, 1.0f, 0.75f); }
    } else if (dev.hs == HS_FLY) { /* uzakta seni izler, yaklasinca yonu kilitlenir (yana kacilabilir) */
        float dx = dev.tx - dev.hx, dy = dev.ty - dev.hy, dz = dev.tz - dev.hz, d = sqrtf(dx * dx + dy * dy + dz * dz);
        if (d > 18.0f) {
            devil_head_lock();
            dx = dev.tx - dev.hx; dy = dev.ty - dev.hy; dz = dev.tz - dev.hz; d = sqrtf(dx * dx + dy * dy + dz * dz);
        }
        float step = (d > 18.0f ? 32.0f : 13.0f) * sk * dt; /* son bolum yavas: vurma penceresi */
        if (d <= step + 0.05f || dev.ht > 8.0f) {
            dev.hx = dev.tx; dev.hy = dev.ty; dev.hz = dev.tz;
            devil_bite();
            dev.hs = HS_BACK; dev.ht = 0; dev.hroar = 0;
        } else { dev.hx += dx / d * step; dev.hy += dy / d * step; dev.hz += dz / d * step; }
    } else if (dev.hs == HS_STUN) { /* once sertce geri sicrar, sonra onunde sersem sersem sallanir */
        float k = sm(clampf(dev.ht / 0.9f, 0, 1));
        float jolt = dev.ht < 0.5f ? sinf(dev.ht / 0.5f * PI) * 7.0f : 0.0f;
        float shk = 2.2f * fmaxf(0.0f, 1.0f - dev.ht / HEAD_STUN_T);
        float fx = -sinf(dev.hyaw), fz = -cosf(dev.hyaw), rx = cosf(dev.hyaw), rz = -sinf(dev.hyaw);
        float wob = sinf(dev.ht * 17.0f) * shk;
        dev.hx = lerp(dev.sx, dev.tx, k) - fx * jolt + rx * wob;
        dev.hy = lerp(dev.sy, dev.ty, k) + sinf(dev.ht * 11.0f) * shk * 0.4f;
        dev.hz = lerp(dev.sz, dev.tz, k) - fz * jolt + rz * wob;
        if (dev.ht >= HEAD_STUN_T) { dev.hs = HS_BACK; dev.ht = 0; say("KENDINE GELIYOR..."); }
    } else if (dev.hs == HS_BACK) { /* eski yerine doner */
        float dx = dev.x - dev.hx, dy = dev.y - dev.hy, dz = dev.z - dev.hz, d = sqrtf(dx * dx + dy * dy + dz * dz);
        float step = (22.0f + dev.ht * 30.0f) * dt;
        dev.hyaw += wrapa(dev.yaw - dev.hyaw) * clampf(dt * 3.0f, 0, 1);
        if (d <= step + 0.5f) {
            dev.hx = dev.x; dev.hy = dev.y; dev.hz = dev.z; dev.hyaw = dev.yaw; dev.ht = 0;
            if (dev.hroar) { /* yerine donunce bagirir */
                dev.hs = HS_ROAR; dev.roar = 1.0f; fin.shake = 1.0f;
                snd(SN_ROAR, 1.0f, 0.45f); snd(SN_ROAR, 0.7f, 0.65f); snd(SN_RUMBLE, 1.0f, 0.6f);
            } else { dev.hs = HS_IDLE; dev.hcool = 12.0f + rndf() * 6.0f; dev.cool = fmaxf(dev.cool, 1.5f); }
        } else { dev.hx += dx / d * step; dev.hy += dy / d * step; dev.hz += dz / d * step; }
    } else { /* HS_ROAR */
        dev.hx = dev.x + sinf(gt * 50.0f) * 0.7f; dev.hy = dev.y + sinf(gt * 43.0f) * 0.5f; dev.hz = dev.z; dev.hyaw = dev.yaw;
        dev.roar = 1.0f; fin.shake = fmaxf(fin.shake, 0.55f);
        if (dev.ht >= HEAD_ROAR_T) {
            dev.hs = HS_IDLE; dev.hroar = 0; dev.boost = HEAD_BOOST_T;
            dev.hcool = 12.0f + rndf() * 6.0f; dev.cool = 1.0f;
        }
    }
}
static void devil_update(float dt) {
    if (!dev.on) return;
    dev.t += dt;
    if (dev.dead) { devil_dying(dt); return; }
    if (dev.hurt > 0) dev.hurt -= dt;
    float bk = dev.boost > 0 ? HEAD_BOOST_K : 1.0f; /* kukremeden sonra kisa sure biraz hizli */
    if (dev.boost > 0) dev.boost -= dt;
    float sk = (dev.phase2 ? 1.25f : 1.0f) * bk;
    dev.rise = clampf((dev.t - DEVIL_HEAD_T) / 10.0f, 0, 1); /* kafa: ellerden sonra */
    float rs = sm(dev.rise);
    float dist = lerp(105.0f, 62.0f, sm(clampf((dev.t - 6.0f) / 50.0f, 0, 1))); /* yavasca yaklasir */
    float tx = pl.x * 0.6f + (VOID_X + 0.5f) * 0.4f + sinf(gt * 0.23f) * 8.0f;
    dev.x += (tx - dev.x) * clampf(dt * 0.8f, 0, 1);
    dev.z = pl.z + dist;
    dev.y = VOID_Y + 28.0f + sinf(gt * 0.4f) * 2.0f - (1.0f - rs) * 90.0f; /* asagidan yukselir */
    float want = atan2f(-(pl.x - dev.x), -(pl.z - dev.z));
    dev.yaw += wrapa(want - dev.yaw) * clampf(dt * 1.5f, 0, 1);
    if (dev.roar > 0) dev.roar -= dt * 0.8f;
    if (dev.rise < 1.0f) {
        float shk = dev.t < DEVIL_HEAD_T ? 0.15f + 0.15f * sm(clampf(dev.t / DEVIL_HANDS_T, 0.0f, 1.0f)) : 0.25f + 0.35f * (1.0f - dev.rise);
        fin.shake = fmaxf(fin.shake, shk);
    }
    if (!dev.tcool && dev.t >= DEVIL_HANDS_T - 0.5f) { /* eller yukseldi: alcak gumbuldeme, sonra kafa gelir */
        dev.tcool = 1; fin.shake = 0.8f;
        snd(SN_RUMBLE, 1.0f, 0.55f); snd(SN_CHARGE, 0.8f, 0.4f);
    }
    if (!dev.rr && dev.rise >= 0.95f) { dev.rr = 1; dev.roar = 1.0f; fin.shake = 1.0f; snd(SN_ROAR, 1.0f, 0.45f); snd(SN_BOOM, 0.8f, 0.5f); }
    int a = dev.atk, h = dev.hand;
    for (int i = 0; i < 2; i++) { /* saldirmayan el dinlenme konumunu izler */
        if (a != 0 && i == h) continue;
        float rx, ry, rz; devil_rest(i, &rx, &ry, &rz);
        float k = clampf(dt * 2.4f, 0, 1);
        dev.h[i][0] += (rx - dev.h[i][0]) * k; dev.h[i][1] += (ry - dev.h[i][1]) * k; dev.h[i][2] += (rz - dev.h[i][2]) * k;
    }
    devil_head_update(dt, sk);
    if (dev.rise < 1.0f) return;
    if (a == 0) {
        if (dev.hs != HS_IDLE || dev.hcool <= 0) return; /* kafa saldirirken eller bekler */
        dev.cool -= dt;
        if (dev.cool <= 0) { /* bir el oyuncuya uzanir */
            dev.atk = 1; dev.hand ^= 1; dev.at = 0; dev.ax = pl.x; dev.az = pl.z;
            snd(SN_CHARGE, 1.0f, 0.5f); dev.roar = 0.8f;
        }
        return;
    }
    float *hp = dev.h[dev.hand];
    if (a == 1) { /* nisan: hedef oyuncuyu GECIKMELI izler -> kosarak kacilabilir */
        dev.at += dt * bk;
        float k = clampf(dt * 0.9f * sk, 0, 1);
        dev.ax += (pl.x - dev.ax) * k; dev.az += (pl.z - dev.az) * k;
        dev.gy = devil_ground(dev.ax, dev.az);
        float ty = pl.y + 12.0f, dx = dev.ax - hp[0], dy = ty - hp[1], dz = dev.az - hp[2];
        float d = sqrtf(dx * dx + dy * dy + dz * dz) + 0.001f, sp = fminf(d * 1.0f, 12.0f) * sk; /* YAVAS uzanir */
        hp[0] += dx / d * sp * dt; hp[1] += dy / d * sp * dt; hp[2] += dz / d * sp * dt;
        float hd = sqrtf(dx * dx + dz * dz);
        if ((dev.at >= 3.0f && hd < 4.0f && fabsf(dy) < 5.0f) || dev.at >= 6.0f) { dev.atk = 2; dev.at = 0; snd(SN_ROAR, 0.8f, 0.7f); }
    } else if (a == 2) { /* inis: kilitlenen noktaya hizla duser */
        dev.at += dt;
        float k = clampf(dt * 4.5f * sk, 0, 1);
        hp[0] += (dev.ax - hp[0]) * k; hp[2] += (dev.az - hp[2]) * k;
        hp[1] -= 24.0f * sk * dt;                                   /* eskiden 60: artik gozle takip edilir */
        if (hp[1] <= dev.gy + 2.0f || dev.at > 3.5f) { hp[1] = dev.gy + 2.0f; devil_impact(); dev.atk = 3; dev.at = 0; }
    } else { /* yerde bekler, sonra geri cekilir */
        dev.at += dt;
        if (dev.at > 3.0f) { /* 3 sn yerde yatar: vurma firsati */
            float rx, ry, rz; devil_rest(dev.hand, &rx, &ry, &rz);
            float dx = rx - hp[0], dy = ry - hp[1], dz = rz - hp[2], d = sqrtf(dx * dx + dy * dy + dz * dz) + 0.001f, sp = fminf(d * 0.8f + 5.0f, 16.0f) * sk;
            hp[0] += dx / d * sp * dt; hp[1] += dy / d * sp * dt; hp[2] += dz / d * sp * dt;
            if (d < 3.0f) { dev.atk = 0; dev.cool = (3.6f + rndf() * 2.0f) / sk; }
        }
    }
}
static void finale_update(float dt) {
    if (fin.flash > 0) fin.flash -= dt * 0.8f;
    if (fin.cd > 0 && fin.cd < 90.0f) fin.cd -= dt;
    if (fin.glitch > 0) fin.glitch -= dt;
    fin.shake = fmaxf(0, fin.shake - dt * 0.8f);
    int in_dark = cur_dim == 1 && boss.on && boss.dead && !void_done;
    if (in_dark && fin.stage == 1) { /* bozuk portal: ara sira titrer ve parazit yapar */
        fin.rumbleT -= dt;
        if (fin.rumbleT <= 0) {
            fin.rumbleT = 1.2f + rndf() * 2.0f; fin.shake = fmaxf(fin.shake, 0.35f + rndf() * 0.3f); fin.glitch = 0.25f + rndf() * 0.3f;
            snd(SN_RUMBLE, 0.45f, 1.2f + rndf() * 0.6f);
        }
    }
    if (in_dark && fin.stage == 2) { /* dunya yavas yavas yok olur */
        fin.t += dt; flying = 0;
        fin.shake = fmaxf(fin.shake, fin.t < 1.2f ? 1.0f : 0.55f);
        fin.rumbleT -= dt;
        if (fin.rumbleT <= 0) { fin.rumbleT = 2.4f; snd(SN_RUMBLE, 1.0f, 0.6f + rndf() * 0.2f); }
        float spd = clampf(fin.rmax / 20.0f, 6.0f, 11.0f);          /* ~20 sn'de tum dunya biter: kosarak kacilamaz */
        float R = fin.rmax - (fin.t - 1.2f) * spd;                  /* kenarlardan merkeze: kalan zemin yaricapi kuculur */
        if (R < -1.0f) R = -1.0f;
        if (fin.ringR - R >= 2.0f || (R <= -1.0f && fin.ringR > -1.0f)) { fin_collapse_in(R, fin.ringR); fin.ringR = R; }
        if (!fin.told && fin.ringR < 40.0f) { fin.told = 1; say("KACACAK YER KALMADI..."); snd(SN_ROAR, 0.8f, 0.5f); }
        if (fin.fallT > 0 || pl.y < 0.5f) fin.fallT += dt; /* dibe dustu: 2 sn sonra isinlan */
        if (fin.fallT >= 2.0f || fin.t > fin.rmax / spd + 14.0f) enter_void();
    }
    if (cur_dim == 3) {
        void_t += dt;
        if (fin.softland && pl.ground) { fin.softland = 0; void_land(); }
        if (!dev.told && void_t > 3.0f) { dev.told = 1; say("BIR SEY YAKLASIYOR..."); snd(SN_RUMBLE, 1.0f, 0.5f); }
        if (!dev.started && void_t > 8.0f) devil_start(0);
        devil_update(dt);
        /* gerilim muzigi: "bir sey yaklasiyor" ile baslar, eller yukselirken artar, savasta en yuksek */
        float mt = 0, mi = 0;
        if (dev.on && !dev.dead) {
            mt = 1.0f;
            if (dev.t < DEVIL_HEAD_T) mi = 0.30f + 0.30f * clampf(dev.t / DEVIL_HANDS_T, 0, 1);
            else mi = 0.60f + 0.25f * dev.rise;
            if (dev.atk == 1 || dev.atk == 2 || dev.hs == HS_CHARGE || dev.hs == HS_FLY) mi += 0.12f;
            if (dev.phase2) mi += 0.10f;
        } else if (!dev.on && void_t > 2.0f) { mt = 0.55f; mi = 0.12f; }
        mus_tgt = mt; mus_it = clampf(mi, 0, 1);
    } else { mus_tgt = 0; mus_it = 0; }
}
static void update_fire(float dt) {
    for (int i = 0; i < MAXFIRE; i++) {
        Fire *f = &fires[i];
        if (!f->on) continue;
        if (gb(f->x, f->y, f->z) != FIRE) { f->on = 0; continue; }
        f->life -= dt; f->tick -= dt;
        if (f->tick <= 0) {
            f->tick = 0.4f;
            float cx = f->x + .5f, cz = f->z + .5f;
            if (fabsf(pl.x - cx) < 0.8f && fabsf(pl.z - cz) < 0.8f && pl.y < f->y + 1 && pl.y + 1.8f > f->y) hurt(1.5f);
            for (int m = 0; m < MAXMOB; m++)
                if (mobs[m].alive && fabsf(mobs[m].e.x - cx) < 0.8f && fabsf(mobs[m].e.z - cz) < 0.8f && mobs[m].e.y < f->y + 1 && mobs[m].e.y + 1.5f > f->y) {
                    mobs[m].hp -= 3; mobs[m].hurt = 0.3f;
                    if (mobs[m].hp <= 0) mobs[m].alive = 0;
                }
            int fuel = 0, wet = 0;
            for (int d = 0; d < 6; d++) {
                int nx = f->x + FN[d][0], ny = f->y + FN[d][1], nz = f->z + FN[d][2];
                u8 nb = gb(nx, ny, nz);
                if (is_water(nb)) wet = 1;
                else if (nb == TNT) prime_tnt(nx, ny, nz, 1.0f + rndf());
                else if (flammable(nb)) { fuel = 1; if (rndf() < 0.35f) set_fire(nx, ny, nz); }
            }
            if (fuel && f->life < 1.5f) f->life = 1.5f;
            if (wet) f->life = 0;
        }
        if (f->life <= 0) { sb(f->x, f->y, f->z, AIR); f->on = 0; }
    }
}
static void update_ptnt(float dt) {
    for (int i = 0; i < MAXPTNT; i++) {
        PTnt *p = &ptnts[i];
        if (!p->on) continue;
        p->e.vy -= 25 * dt;
        phys_move(&p->e, 0.4f, 0.9f, dt);
        if (p->e.ground) { p->e.vx *= 0.8f; p->e.vz *= 0.8f; }
        p->fuse -= dt;
        if (p->e.y < -10) { p->on = 0; continue; }
        if (p->fuse <= 0) { p->on = 0; explode((int)floorf(p->e.x), (int)floorf(p->e.y + 0.5f), (int)floorf(p->e.z), 4, 0); }
    }
}
static void update_particles(float dt) {
    for (int i = 0; i < MAXPART; i++) {
        Part *p = &parts[i];
        if (!p->on) continue;
        p->life -= dt;
        if (p->life <= 0) { p->on = 0; continue; }
        p->vy -= 18 * dt;
        p->x += p->vx * dt; p->y += p->vy * dt; p->z += p->vz * dt;
        if (solid_b(gb((int)floorf(p->x), (int)floorf(p->y - 0.05f), (int)floorf(p->z)))) { p->vy = 0; p->vx *= 0.6f; p->vz *= 0.6f; }
    }
}
static void update_items(float dt) {
    for (int i = 0; i < MAXITEM; i++) {
        Item *it = &items[i];
        if (!it->alive) continue;
        it->age += dt;
        if (it->age > 300) { it->alive = 0; continue; }
        if (in_water(it->e.x, it->e.y + 0.1f, it->e.z)) { /* suda yuzer ve akintiyla gider */
            float flx, flz, k = clampf(4 * dt, 0, 1);
            water_flow(it->e.x, it->e.y + 0.1f, it->e.z, &flx, &flz);
            it->e.vx += (flx * 1.4f - it->e.vx) * k; it->e.vz += (flz * 1.4f - it->e.vz) * k;
            it->e.vy += (0.7f - it->e.vy) * k;
        } else {
            it->e.vy -= 20 * dt;
            if (it->e.ground) { it->e.vx *= 0.8f; it->e.vz *= 0.8f; }
        }
        phys_move(&it->e, 0.15f, 0.3f, dt);
        if (it->e.y < -10) { it->alive = 0; continue; }
        if (cave.on && !cur_dim && !cave.state && it->id == KEYCORE && it->e.ground &&
            fabsf(it->e.x - (cave.x + .5f)) < 1.4f && fabsf(it->e.z - (cave.z + 4.5f)) < 1.4f && fabsf(it->e.y - cave.y) < 1.2f) {
            if (--it->n == 0) it->alive = 0; /* yere atilan anahtar cekirdegi de muhru cozer */
            gate_start();
            continue;
        }
        if (it->id == KEYCORE && cur_dim == 1 && boss.on && boss.dead && fin.stage < 2 && fin.cd <= 0) { /* cekirdek arena portalina atildi */
            float px = it->e.x - (boss.cx + .5f), pz = it->e.z - (boss.cz + .5f);
            if (fabsf(px) < 2.6f && fabsf(pz) < 2.4f && it->e.y > boss.cy - 0.6f && it->e.y < boss.cy + 5.0f) {
                if (--it->n <= 0) it->alive = 0;
                finale_core();
                continue;
            }
        }
        if (it->age > it->delay) {
            float dx = pl.x - it->e.x, dy = pl.y + 0.8f - it->e.y, dz = pl.z - it->e.z;
            if (dx * dx + dy * dy + dz * dz < 2.0f) {
                add_d = it->d;
                int left = add_item(it->id, it->n);
                if (left < it->n) snd(SN_PICK, 0.55f, 0.9f + rndf() * 0.35f);
                it->n = left;
                if (!left) it->alive = 0;
            }
        }
    }
}

static void update_time(float dt) {
    if (timeMode == 0) dayT += dt / 600.0f;
    else dayT = timeMode == 1 ? 0.25f : 0.75f;
    if (dayT >= 1) dayT -= 1;
    dayf = cur_dim ? 0 : clampf(sinf(dayT * 2 * PI) * 2.0f + 0.4f, 0, 1);
}
static float wtick, gtick;
static void sim_update(float dt) {
    gtick += dt;
    if (gtick >= 0.08f) { gtick = 0; q_run(&gq, grav_check, 96); }
    wtick += dt;
    if (wtick >= 0.22f) { wtick = 0; q_run(&wq, water_update, 320); }
    update_fall(dt);
    farm_tick();
}

/* ---------------- 3D cizim ---------------- */
static const int BQ[6][4] = {{1,3,7,5},{4,6,2,0},{2,3,7,6},{0,1,5,4},{4,5,7,6},{0,1,3,2}};
static const float BSH[6] = {0.78f, 0.78f, 1.0f, 0.5f, 0.88f, 0.88f};
static int box_id, box_tile = -1, box_alpha = 255;
/* kose toplayici: ayni durumdaki kucuk parcalar tek cizim komutunda gider */
#define BATCH 720
static V3 *bat;
static int batn, baton;
static void bat_flush(void) {
    if (batn) sceGumDrawArray(GU_TRIANGLES, VT3, batn, 0, bat);
    bat = NULL; batn = 0;
}
static V3 *vbuf(int n) {
    if (!baton) return sceGuGetMemory(n * sizeof(V3));
    if (batn + n > BATCH) bat_flush();
    if (!bat) bat = sceGuGetMemory(BATCH * sizeof(V3));
    batn += n;
    return bat + batn - n;
}
static void vdraw(const V3 *v, int n) {
    if (!baton) sceGumDrawArray(GU_TRIANGLES, VT3, n, 0, v);
}
static void box(float cx, float cy, float cz, float hx, float hy, float hz, float yw, int r, int g, int b) {
    V3 *v = vbuf(36);
    float s = sinf(yw), c = cosf(yw), px[8], py[8], pz[8];
    for (int i = 0; i < 8; i++) {
        float lx = (i & 1) ? hx : -hx, ly = (i & 2) ? hy : -hy, lz = (i & 4) ? hz : -hz;
        px[i] = cx + lx * c + lz * s; py[i] = cy + ly; pz[i] = cz - lx * s + lz * c;
    }
    static const int T[6] = {0, 1, 2, 0, 2, 3};
    int k = 0;
    if (cur_dim) { r = (int)(r * (DIM_R + 0.12f)); g = (int)(g * (DIM_G + 0.12f)); b = (int)(b * (DIM_B + 0.15f)); }
    for (int f = 0; f < 6; f++) {
        u8 col[3] = {(u8)r, (u8)g, (u8)b};
        u32 cc = mk(col, BSH[f], box_alpha);
        int tile = box_tile >= 0 ? box_tile : (box_id > 0 ? TILE[box_id][f == 2 ? 0 : (f == 3 ? 2 : 1)] : -1);
        for (int t = 0; t < 6; t++) {
            int i = BQ[f][T[t]];
            v[k].u = v[k].v = 0;
            if (tile >= 0) { int lp[3] = {i & 1, (i >> 1) & 1, (i >> 2) & 1}; face_uvp(f, lp, tile, &v[k].u, &v[k].v); }
            v[k].c = cc; v[k].x = px[i]; v[k].y = py[i]; v[k].z = pz[i]; k++;
        }
    }
    vdraw(v, 36);
}
/* ---- kamera ve gorus piramidi ---- */
static struct { float ex, ey, ez, f[3], r[3], u[3], th, tv, kh, kv, far, pl[4][3]; } cam;
static void cam_update(float fovy, float far_) {
    cam.ex = pl.x; cam.ey = pl.y + eyeH; cam.ez = pl.z;
    look_dir(&cam.f[0], &cam.f[1], &cam.f[2]);
    cam.r[0] = cosf(yaw); cam.r[1] = 0; cam.r[2] = -sinf(yaw);
    cam.u[0] = cam.r[1] * cam.f[2] - cam.r[2] * cam.f[1];
    cam.u[1] = cam.r[2] * cam.f[0] - cam.r[0] * cam.f[2];
    cam.u[2] = cam.r[0] * cam.f[1] - cam.r[1] * cam.f[0];
    cam.tv = tanf(fovy * 0.5f * PI / 180.0f);
    cam.th = cam.tv * 16.0f / 9.0f;
    cam.kh = sqrtf(1 + cam.th * cam.th);
    cam.kv = sqrtf(1 + cam.tv * cam.tv);
    cam.far = far_;
    for (int i = 0; i < 3; i++) { /* sol, sag, alt, ust duzlem normalleri (iceri dogru) */
        cam.pl[0][i] = cam.f[i] * cam.th + cam.r[i];
        cam.pl[1][i] = cam.f[i] * cam.th - cam.r[i];
        cam.pl[2][i] = cam.f[i] * cam.tv + cam.u[i];
        cam.pl[3][i] = cam.f[i] * cam.tv - cam.u[i];
    }
}
/* eksen hizali kutu gorus piramidine degiyor mu: kureden cok daha siki, bosuna bolum yuklenmez */
static int box_in_view(float x0, float y0, float z0, float s) {
    float lo[3] = {x0 - cam.ex, y0 - cam.ey, z0 - cam.ez};
    for (int p = 0; p < 4; p++) {
        float d = 0;
        for (int i = 0; i < 3; i++) d += cam.pl[p][i] * (cam.pl[p][i] > 0 ? lo[i] + s : lo[i]);
        if (d < 0) return 0;
    }
    float mn = 0, mx = 0;
    for (int i = 0; i < 3; i++) {
        mn += cam.f[i] * (cam.f[i] > 0 ? lo[i] : lo[i] + s);
        mx += cam.f[i] * (cam.f[i] > 0 ? lo[i] + s : lo[i]);
    }
    return mx >= 0 && mn <= cam.far;
}
/* (x,y,z) merkezli R yaricapli kure ekranda gorunebilir mi */
static int in_view(float x, float y, float z, float R) {
    float dx = x - cam.ex, dy = y - cam.ey, dz = z - cam.ez;
    float d = dx * cam.f[0] + dy * cam.f[1] + dz * cam.f[2];
    if (d < -R || d > cam.far + R) return 0;
    float h = dx * cam.r[0] + dz * cam.r[2];
    if (fabsf(h) > d * cam.th + R * cam.kh) return 0;
    float v = dx * cam.u[0] + dy * cam.u[1] + dz * cam.u[2];
    return fabsf(v) <= d * cam.tv + R * cam.kv;
}

/* mob govde parcasi: lx = saga, ly = yukari, lz = ileri; part_k tum modeli buyutur */
static float part_k = 1.0f;
static void part(const Mob *m, float lx, float ly, float lz, float hx, float hy, float hz, int r, int g, int b) {
    float w = m->yaw, fx = -sinf(w), fz = -cosf(w), rx = cosf(w), rz = -sinf(w), k = part_k;
    if (m->hurt > 0) { r = 255; g /= 3; b /= 3; }
    lx *= k; ly *= k; lz *= k;
    box(m->e.x + rx * lx + fx * lz, m->e.y + ly, m->e.z + rz * lx + fz * lz, hx * k, hy * k, hz * k, w, r, g, b);
}
/* SHEERHA (patlayici mob): mavi, tekerlekli kaplumbaga - iskelet kafa, kemik rengi seytan kulaklari, sirtinda kahverengi daire */
static void bwheel(const Mob *m, float x, float z, float ang) {
    const float cy = 0.22f; /* tekerlek merkezi: govde icinde kalan aksla ayni yukseklik */
    float s = x > 0 ? 1.0f : -1.0f, ox = 0.05f * sinf(ang), oz = 0.05f * cosf(ang);
    part(m, x, cy, z, 0.06f, 0.15f, 0.065f, 28, 28, 34);                           /* lastik: sekiz kose */
    part(m, x, cy, z, 0.06f, 0.065f, 0.15f, 28, 28, 34);
    part(m, x, cy, z, 0.06f, 0.108f, 0.108f, 28, 28, 34);
    part(m, x + s * 0.05f, cy, z, 0.015f, 0.075f, 0.075f, 150, 150, 160);           /* jant */
    part(m, x + s * 0.065f, cy + ox, z + oz, 0.012f, 0.025f, 0.025f, 240, 240, 245); /* donen kol */
    part(m, x + s * 0.065f, cy - ox, z - oz, 0.012f, 0.025f, 0.025f, 240, 240, 245);
}
static void draw_sheerha(const Mob *m, float sw) {
    float fuse = clampf(m->atk / 1.5f, 0, 1);
    int flash = fuse > 0 && (((int)(gt * (8 + fuse * 14))) & 1);
    float pulse = 0.5f + 0.5f * sinf(gt * (4 + fuse * 20));
    float ang = m->anim * 1.3f;
    int b1r = flash ? 255 : 36,  b1g = flash ? 245 : 104, b1b = flash ? 235 : 225;  /* kabuk alt */
    int b2r = flash ? 255 : 52,  b2g = flash ? 250 : 128, b2b = flash ? 240 : 240;  /* kabuk orta */
    int b3r = flash ? 255 : 74,  b3g = flash ? 250 : 156, b3b = flash ? 245 : 255;  /* kabuk ust */
    const int BR = 238, BG = 233, BB = 216;                                          /* kemik rengi */
    (void)sw;
    part_k = 1.0f + fuse * 0.28f;

    /* sasi govdenin iki yanindan tekerlere kadar uzanir: tekerler govdeye bitisik */
    part(m, 0, 0.29f, 0, 0.34f, 0.09f, 0.42f, 22, 62, 150);
    for (int s = -1; s <= 1; s += 2)
        for (int k = -1; k <= 1; k += 2) bwheel(m, s * 0.37f, k * 0.28f, ang);
    part(m, 0, 0.22f, 0.28f, 0.37f, 0.02f, 0.02f, 70, 70, 78);                     /* akslar govdenin icinden gecer */
    part(m, 0, 0.22f, -0.28f, 0.37f, 0.02f, 0.02f, 70, 70, 78);

    /* mavi kabuk: ust uste uc kat */
    part(m, 0, 0.42f, -0.04f, 0.33f, 0.08f, 0.40f, b1r, b1g, b1b);
    part(m, 0, 0.53f, -0.04f, 0.27f, 0.05f, 0.33f, b2r, b2g, b2b);
    part(m, 0, 0.60f, -0.04f, 0.19f, 0.03f, 0.24f, b3r, b3g, b3b);
    part(m, 0, 0.485f, 0.37f, 0.30f, 0.012f, 0.012f, 20, 55, 130);                  /* on kenar cizgisi */

    /* sirtin ortasinda kahverengi daire */
    part(m, 0, 0.635f, -0.04f, 0.13f, 0.010f, 0.07f, 140, 88, 44);
    part(m, 0, 0.635f, -0.04f, 0.07f, 0.010f, 0.13f, 140, 88, 44);
    part(m, 0, 0.635f, -0.04f, 0.10f, 0.010f, 0.10f, 140, 88, 44);
    part(m, 0, 0.640f, -0.04f, 0.05f, 0.010f, 0.05f, 104, 62, 28);

    part(m, 0, 0.34f, -0.47f, 0.04f, 0.04f, 0.06f, 36, 104, 225);                   /* kuyruk */

    /* iskelet kafa */
    part(m, 0, 0.40f, 0.40f, 0.08f, 0.07f, 0.08f, BR - 10, BG - 11, BB - 12);       /* boyun */
    part(m, 0, 0.54f, 0.52f, 0.17f, 0.11f, 0.15f, BR, BG, BB);                      /* kafatasi */
    part(m, 0, 0.67f, 0.51f, 0.14f, 0.03f, 0.13f, BR, BG, BB);                      /* ust kubbe */
    part(m, 0, 0.285f, 0.54f, 0.125f, 0.045f, 0.12f, BR - 8, BG - 9, BB - 10);      /* alt cene: asagi acik */
    for (int s = -1; s <= 1; s += 2) {
        part(m, s * 0.125f, 0.38f, 0.58f, 0.015f, 0.05f, 0.09f, BR - 8, BG - 9, BB - 10); /* cene mafsali */
        part(m, s * 0.15f, 0.47f, 0.655f, 0.035f, 0.035f, 0.03f, BR, BG, BB);       /* elmacik kemikleri */
        part(m, s * 0.09f, 0.565f, 0.672f, 0.058f, 0.06f, 0.008f, 14, 10, 12);      /* goz yuvalari */
        part(m, s * 0.09f, 0.565f, 0.679f, 0.032f, 0.032f, 0.006f, 255, 190 + (int)(60 * pulse), 20); /* sari gozler */
        part(m, s * 0.115f, 0.640f, 0.676f, 0.04f, 0.014f, 0.008f, BR - 52, BG - 52, BB - 50); /* kaslar */
        part(m, s * 0.063f, 0.626f, 0.676f, 0.03f, 0.014f, 0.008f, BR - 52, BG - 52, BB - 50);
    }
    part(m, 0, 0.490f, 0.672f, 0.013f, 0.014f, 0.008f, 24, 20, 20);                 /* burun: ters kalp */
    part(m, -0.017f, 0.463f, 0.672f, 0.012f, 0.026f, 0.008f, 24, 20, 20);
    part(m, 0.017f, 0.463f, 0.672f, 0.012f, 0.026f, 0.008f, 24, 20, 20);
    part(m, 0, 0.375f, 0.664f, 0.11f, 0.047f, 0.006f, 30, 24, 24);                  /* acik agizin ici */
    for (int g = -2; g <= 2; g++) part(m, g * 0.04f, 0.408f, 0.670f, 0.009f, 0.016f, 0.006f, 250, 247, 235);       /* ust disler (kucuk) */
    for (int g = -1; g <= 2; g++) part(m, g * 0.04f - 0.02f, 0.348f, 0.670f, 0.009f, 0.016f, 0.006f, 244, 240, 226); /* alt disler (kucuk) */

    /* seytan kulaklari: yana ve yukari sivrilir, iskeletle ayni renk */
    for (int s = -1; s <= 1; s += 2) {
        part(m, s * 0.205f, 0.61f, 0.50f, 0.035f, 0.035f, 0.03f, BR, BG, BB);
        part(m, s * 0.235f, 0.665f, 0.50f, 0.028f, 0.035f, 0.025f, BR, BG, BB);
        part(m, s * 0.255f, 0.72f, 0.50f, 0.018f, 0.035f, 0.018f, BR, BG, BB);
    }
    part_k = 1.0f;
}
static void draw_sheep(const Mob *m, float sw) {
    int shorn = m->shorn > 0;
    for (int s = -1; s <= 1; s += 2)
        for (int k = -1; k <= 1; k += 2) {
            float st = sw * 0.14f * s * k;
            part(m, s * 0.19f, 0.22f, k * 0.28f + st, 0.075f, 0.22f, 0.075f, 66, 56, 52);
            if (!shorn) part(m, s * 0.19f, 0.40f, k * 0.28f + st * 0.5f, 0.105f, 0.08f, 0.105f, 226, 224, 214);
        }
    if (shorn) part(m, 0, 0.64f, 0, 0.25f, 0.21f, 0.43f, 218, 178, 164);
    else { /* kabarik yun */
        part(m, 0, 0.70f, -0.02f, 0.36f, 0.27f, 0.47f, 236, 234, 226);
        part(m, 0, 0.99f, -0.06f, 0.27f, 0.05f, 0.35f, 248, 247, 240);
        part(m, 0, 0.71f, -0.04f, 0.42f, 0.18f, 0.34f, 226, 224, 214);
        part(m, 0, 0.74f, -0.51f, 0.22f, 0.17f, 0.07f, 244, 243, 236);
    }
    part(m, 0, 0.87f, 0.55f, 0.17f, 0.18f, 0.17f, 82, 68, 62);                       /* bas */
    if (!shorn) part(m, 0, 1.07f, 0.52f, 0.19f, 0.07f, 0.15f, 246, 245, 238);
    part(m, 0, 0.78f, 0.735f, 0.10f, 0.075f, 0.025f, 110, 90, 84);                   /* burun */
    for (int s = -1; s <= 1; s += 2) {
        part(m, s * 0.235f, 0.93f, 0.52f, 0.075f, 0.035f, 0.05f, 82, 68, 62);        /* kulaklar */
        part(m, s * 0.09f, 0.93f, 0.728f, 0.04f, 0.035f, 0.008f, 245, 245, 245);     /* gozler */
        part(m, s * 0.09f, 0.93f, 0.740f, 0.018f, 0.025f, 0.006f, 15, 15, 20);
    }
}
/* domuz: koyunla ayni detay seviyesi - katmanli govde, tirnakli bacaklar, diskli burun, kulaklar, kivrik kuyruk */
static void draw_pig(const Mob *m, float sw) {
    const int BR = 236, BG = 148, BB = 160;   /* govde */
    const int LR = 247, LG = 174, LB = 182;   /* acik ton */
    const int MR = 224, MG = 136, MB = 150;   /* orta ton */
    const int DR = 206, DG = 114, DB = 128;   /* koyu ton */
    for (int s = -1; s <= 1; s += 2)
        for (int k = -1; k <= 1; k += 2) {
            float st = sw * 0.14f * s * k;
            part(m, s * 0.20f, 0.19f, k * 0.31f + st, 0.10f, 0.17f, 0.10f, MR, MG, MB);          /* bacak */
            part(m, s * 0.20f, 0.035f, k * 0.31f + st, 0.108f, 0.035f, 0.108f, 86, 58, 62);      /* tirnak */
        }
    part(m, 0, 0.53f, 0, 0.34f, 0.20f, 0.50f, BR, BG, BB);                                       /* govde */
    part(m, 0, 0.70f, -0.02f, 0.29f, 0.04f, 0.45f, LR, LG, LB);                                  /* sirt ustu */
    part(m, 0, 0.335f, 0, 0.29f, 0.03f, 0.45f, LR, LG, LB);                                      /* karin */
    part(m, 0, 0.55f, -0.515f, 0.30f, 0.17f, 0.015f, MR, MG, MB);                                /* kalca arka */
    for (int s = -1; s <= 1; s += 2) {
        part(m, s * 0.352f, 0.52f, -0.30f, 0.014f, 0.15f, 0.17f, MR, MG, MB);                    /* but */
        part(m, s * 0.352f, 0.54f, 0.30f, 0.014f, 0.14f, 0.15f, MR, MG, MB);                     /* omuz */
        part(m, s * 0.356f, 0.62f, -0.12f, 0.012f, 0.06f, 0.09f, DR, DG, DB);                    /* yan leke */
    }
    part(m, 0, 0.60f, -0.56f, 0.022f, 0.022f, 0.045f, DR, DG, DB);                               /* kivrik kuyruk */
    part(m, 0, 0.66f, -0.60f, 0.022f, 0.04f, 0.022f, DR, DG, DB);

    part(m, 0, 0.65f, 0.62f, 0.23f, 0.21f, 0.18f, BR, BG, BB);                                   /* bas */
    part(m, 0, 0.85f, 0.60f, 0.19f, 0.025f, 0.15f, LR, LG, LB);                                  /* alin */
    part(m, 0, 0.47f, 0.64f, 0.18f, 0.03f, 0.14f, LR, LG, LB);                                   /* cene alti */
    part(m, 0, 0.57f, 0.84f, 0.14f, 0.095f, 0.06f, 252, 186, 190);                               /* burun */
    part(m, 0, 0.57f, 0.905f, 0.125f, 0.08f, 0.012f, DR, DG, DB);                                /* burun diski */
    for (int s = -1; s <= 1; s += 2) {
        part(m, s * 0.236f, 0.62f, 0.64f, 0.012f, 0.13f, 0.12f, LR, LG, LB);                     /* yanak */
        part(m, s * 0.045f, 0.58f, 0.920f, 0.022f, 0.03f, 0.006f, 100, 48, 62);                  /* burun delikleri */
        part(m, s * 0.16f, 0.885f, 0.56f, 0.065f, 0.035f, 0.065f, DR, DG, DB);                   /* kulak */
        part(m, s * 0.205f, 0.915f, 0.56f, 0.030f, 0.045f, 0.05f, DR, DG, DB);                   /* kulak ucu */
        part(m, s * 0.10f, 0.71f, 0.805f, 0.042f, 0.04f, 0.008f, 250, 250, 250);                 /* goz agi */
        part(m, s * 0.10f, 0.71f, 0.816f, 0.022f, 0.03f, 0.006f, 28, 16, 22);                    /* gozbebegi */
        part(m, s * 0.10f, 0.765f, 0.806f, 0.05f, 0.011f, 0.006f, DR, DG, DB);                   /* kas */
    }
}
static void draw_mobs(void) {
    for (int i = 0; i < MAXMOB; i++) {
        Mob *m = &mobs[i];
        if (!m->alive || !in_view(m->e.x, m->e.y + 1, m->e.z, 1.6f)) continue;
        float sw = sinf(m->anim) * clampf(sqrtf(m->e.vx * m->e.vx + m->e.vz * m->e.vz), 0, 1);
        if (m->type == MOB_SHEERHA) draw_sheerha(m, sw);
        else if (m->type == MOB_SHEEP) draw_sheep(m, sw);
        else if (m->type == MOB_ZOMBIE) {
            part(m, -0.13f, 0.36f, sw * 0.22f, 0.11f, 0.36f, 0.12f, 70, 66, 62);
            part(m, 0.13f, 0.36f, -sw * 0.22f, 0.11f, 0.36f, 0.12f, 70, 66, 62);
            part(m, 0, 1.05f, 0, 0.25f, 0.34f, 0.15f, 122, 84, 52);
            part(m, 0, 1.64f, 0, 0.25f, 0.25f, 0.25f, 108, 150, 84);
            part(m, -0.10f, 1.68f, 0.26f, 0.05f, 0.035f, 0.01f, 200, 30, 20);
            part(m, 0.10f, 1.68f, 0.26f, 0.05f, 0.035f, 0.01f, 200, 30, 20);
            part(m, 0, 1.52f, 0.26f, 0.11f, 0.03f, 0.01f, 40, 50, 30);
            part(m, -0.34f, 1.24f + sw * 0.04f, 0.28f, 0.09f, 0.09f, 0.34f, 96, 134, 74);
            part(m, 0.34f, 1.24f - sw * 0.04f, 0.28f, 0.09f, 0.09f, 0.34f, 96, 134, 74);
        } else draw_pig(m, sw);
    }
}

/* ---------------- KARA SHEERHA cizimi ---------------- */
static float bjx, bjy, bjz;
static void ebox(float cx, float cy, float cz, float hx, float hy, float hz, float yw, int r, int g, int b) {
    int sd = cur_dim; cur_dim = 0; /* parlayan parca: karanlik tonu uygulanmaz */
    box(cx, cy, cz, hx, hy, hz, yw, r, g, b);
    cur_dim = sd;
}
static void bpart(float lx, float ly, float lz, float hx, float hy, float hz, int r, int g, int b) {
    float w = boss.yaw, fx = -sinf(w), fz = -cosf(w), rx = cosf(w), rz = -sinf(w);
    if (boss.hurt > 0) { r = 255; g /= 3; b /= 3; }
    box(boss.x + rx * lx + fx * lz + bjx, boss.y + ly + bjy, boss.z + rz * lx + fz * lz + bjz, hx, hy, hz, w, r, g, b);
}
static void bglow(float lx, float ly, float lz, float hx, float hy, float hz, int r, int g, int b) {
    float w = boss.yaw, fx = -sinf(w), fz = -cosf(w), rx = cosf(w), rz = -sinf(w);
    ebox(boss.x + rx * lx + fx * lz + bjx, boss.y + ly + bjy, boss.z + rz * lx + fz * lz + bjz, hx, hy, hz, w, r, g, b);
}
static void draw_boss_body(void) {
    float r = boss.rise, tk = 0.55f + 0.45f * r, rear = boss.rear, k = 1.0f - r;
    float sink = boss.state == BS_DEAD ? clampf(boss.t / 4.5f, 0, 1) : 0, sh = boss.shk * 0.07f;
    float pulse = 0.5f + 0.5f * sinf(gt * 9);
    bjx = sinf(gt * 63) * sh; bjz = cosf(gt * 57) * sh; bjy = -sink * 2.4f + rear * 0.35f;
    int sd = cur_dim;
    if (boss.light > 0.4f) cur_dim = 0; /* arena yanarken govde gercek renkleriyle gorunur */
    for (int s = -1; s <= 1; s += 2) { /* tank palet(ler)i ve tekerler */
        bpart(s * 1.55f, 0.55f * tk, 0, 0.42f, 0.55f * tk, 2.0f, 24, 24, 30);
        bpart(s * 1.55f, 1.14f * tk, 0, 0.5f, 0.06f, 2.1f, 40, 40, 48);
        for (int w = 0; w < 4; w++) {
            float z = -1.35f + w * 0.9f, ang = boss.wheel + w * 0.9f;
            bpart(s * 1.98f, 0.5f * tk, z, 0.07f, 0.38f * tk, 0.38f, 72, 74, 84);
            bpart(s * 2.06f, 0.5f * tk + 0.22f * tk * sinf(ang), z + 0.22f * cosf(ang), 0.05f, 0.07f, 0.07f, 210, 210, 220);
        }
    }
    bpart(0, 0.95f * tk, -0.1f, 1.25f, 0.35f * tk, 1.9f, 40, 40, 48);                        /* alt govde */
    bpart(0, 1.45f * tk + 0.1f, -0.15f, 1.15f, 0.25f * tk + 0.05f, 1.7f, 80, 82, 94);         /* kabuk: uc kat */
    bpart(0, 1.85f * tk + 0.2f * r, -0.15f, 0.9f, 0.2f * tk + 0.03f, 1.35f, 70, 72, 84);
    bpart(0, 2.15f * tk + 0.3f * r, -0.15f, 0.55f, 0.15f * tk, 0.9f, 104, 106, 120);
    for (int i = -1; i <= 1; i++) bpart(i * 0.45f, 2.3f * tk + 0.3f * r, -0.15f, 0.12f, 0.03f, 0.3f, 56, 58, 68); /* kabuk plakalari */
    bpart(0, 0.9f * tk, -2.05f, 0.22f, 0.2f * tk, 0.3f, 30, 30, 36);                          /* kuyruk */
    if (r > 0.1f) { /* kafa: buyuk, kara, kucuk boynuzlu, iki kucuk goz */
        float hz = lerp(0.2f, 2.25f, r), hy = 1.2f + 0.3f * r + rear * 0.9f, op = boss.openM;
        int er = 255, eg = 40, eb = 25; float es = 0.11f;
        switch (boss.state) {
        case BS_WAKE: er = 150 + (int)(90 * pulse); eg = 80; eb = 10; break;
        case BS_HUNT: er = 255; eg = 200; eb = 50; break;
        case BS_BLINK: case BS_STARE: er = 255; eg = 245; eb = 150; es = 0.15f; break;
        case BS_DEAD: er = 90; eg = 20; eb = 10; es = 0.08f; break;
        default: break;
        }
        bpart(0, hy - 0.1f, hz * 0.55f, 0.55f, 0.5f, 0.35f + hz * 0.3f, 22, 22, 28);        /* boyun */
        bpart(0, hy, hz, 0.85f, 0.7f, 0.8f, 30, 30, 38);                                      /* kafa */
        bpart(0, hy - 0.55f - 0.25f * op, hz + 0.2f, 0.7f, 0.18f, 0.62f, 22, 22, 28);        /* alt cene */
        bpart(0, hy + 0.38f, hz + 0.78f, 0.8f, 0.08f, 0.05f, 14, 14, 18);                    /* kas cizgisi */
        for (int s = -1; s <= 1; s += 2) {
            bpart(s * 0.62f, hy + 0.82f, hz - 0.1f, 0.16f, 0.22f, 0.16f, 20, 20, 26);        /* boynuzlar */
            bpart(s * 0.66f, hy + 1.1f, hz - 0.1f, 0.09f, 0.14f, 0.09f, 54, 54, 64);
            bglow(s * 0.42f, hy + 0.22f, hz + 0.82f, es, es, 0.02f, er, eg, eb);             /* gozler */
        }
        bpart(0, hy - 0.3f - 0.1f * op, hz + 0.81f, 0.5f, 0.1f + 0.1f * op, 0.02f, 8, 6, 8); /* agiz */
        if (op > 0.05f) bglow(0, hy - 0.3f - 0.1f * op, hz + 0.83f, 0.4f * op, 0.08f + 0.08f * op, 0.02f, 255, 150 + (int)(90 * pulse), 40);
    }
    if (k > 0.03f) { /* uyurken: kalkik gri uzuvlar ve ustte turuncu isik cizgileri */
        for (int s = -1; s <= 1; s += 2)
            for (int q = -1; q <= 1; q += 2) bpart(s * 2.2f, 0.9f + 0.4f * k, q * 1.0f, 0.1f, 0.35f + 0.5f * k, 0.1f, 70, 72, 82);
        for (int i = 0; i < 6; i++) {
            float a = i * 1.047f + 0.3f;
            ebox(boss.x + cosf(a) * 2.7f, boss.y + 3.3f + 0.4f * sinf((float)i + gt * 2), boss.z + sinf(a) * 2.7f, 0.05f, 0.7f * k, 0.05f, 0, 255, 130, 20);
        }
    }
    cur_dim = sd;
}
static void draw_boss_beam(void) {
    float fx = -sinf(boss.yaw), fz = -cosf(boss.yaw), cp = cosf(boss.aimP), sp = sinf(boss.aimP);
    float dx = fx * cp, dy = sp, dz = fz * cp;
    float mx = boss.x + fx * BEAM_FWD, my = boss.y + BEAM_Y, mz = boss.z + fz * BEAM_FWD;
    float pulse = 0.5f + 0.5f * sinf(gt * 50);
    for (float L = 0.4f; L < boss.beamLen; L += 0.9f) {
        ebox(mx + dx * L, my + dy * L, mz + dz * L, 0.28f, 0.28f, 0.28f, 0, 255, 70 + (int)(80 * pulse), 30);
        ebox(mx + dx * L, my + dy * L, mz + dz * L, 0.13f, 0.13f, 0.13f, 0, 255, 240, 200);
    }
    if (boss.beamHit) { float e = 0.55f + 0.2f * pulse; ebox(mx + dx * boss.beamLen, my + dy * boss.beamLen, mz + dz * boss.beamLen, e, e, e, 0, 255, 160, 60); }
}
static void draw_boss_warn(void) { /* hucum yolu: yerde kirmizi serit */
    float yw = atan2f(boss.dirx, boss.dirz), pulse = 0.5f + 0.5f * sinf(gt * 30);
    int n = (int)(boss.rushTot / 2.0f);
    for (int i = 1; i <= n; i++)
        ebox(boss.x + boss.dirx * i * 2.0f, boss.y + 0.08f, boss.z + boss.dirz * i * 2.0f, 1.4f, 0.04f, 1.0f, yw, 200 + (int)(55 * pulse), 20, 20);
}
static void draw_boss_portal(void) {
    float cx = boss.cx + 0.5f, cz = boss.cz + 0.5f, y0 = (float)boss.cy;
    if (!in_view(cx, y0 + 2, cz, 4.0f)) return;
    if (fin.stage >= 2) return; /* portal patladi */
    int gl = fin.stage == 1;    /* ilk cekirdek: portal bozulur, parazit yapar */
    for (int k = 0; k < 8; k++) {
        float ph = gt * 2.0f + k * 0.8f, jx = 0;
        int r = 90 + (int)(70 * sinf(ph)), g = 20 + (int)(30 * sinf(ph * 1.3f)), b = 200 + (int)(55 * sinf(ph * 0.7f));
        if (gl) {
            u32 hv = hsh(k, (int)(gt * 12.0f), 3);
            if (hv % 5 == 0) continue;                                  /* kopan satirlar */
            jx = (float)((int)((hv >> 4) % 100) - 50) * (fin.glitch > 0 ? 0.012f : 0.004f);
            if (hv % 7 == 0) { r = 255; g = 40; b = 70; }              /* kirmizi parazit */
            else if (hv % 11 == 0) { r = 40; g = 255; b = 120; }
        }
        ebox(cx + jx, y0 + 0.25f + k * 0.5f, cz, 1.48f, 0.25f, 0.06f, 0, r, g, b);
    }
    ebox(cx + sinf(gt * 2) * 0.8f, y0 + 2.0f + sinf(gt * 1.7f) * 1.2f, cz, 0.3f, 0.3f, 0.07f, 0, 230, 160, 255);
}
static void draw_boss(void) {
    if (cur_dim != 1 || !boss.on) return;
    baton = 1;
    if (boss.dead) draw_boss_portal();
    else {
        if (in_view(boss.x, boss.y + 1.5f, boss.z, 6.5f)) draw_boss_body();
        if (boss.beamOn) draw_boss_beam();
        if (boss.state == BS_FIGHT && boss.atk == BA_REV && boss.at >= boss_lock_t()) draw_boss_warn();
    }
    bat_flush(); baton = 0;
}

/* ---------------- KARA SEYTAN cizimi: dev kafa + iki el ---------------- */
static u32 void_sky(void) {
    float r = dev.on ? clampf(dev.roar, 0, 1) : 0.0f; /* yalnizca kukremede kisa kirmizi kivilcim */
    return RGBA(14 + (int)(22 * r), 7, 26 + (int)(4 * r), 255); /* koyu mor: karanlik ama siluetler secilir */
}
static void dpart(float ox, float oy, float oz, float yw, float lx, float ly, float lz, float hx, float hy, float hz, int r, int g, int b, int glow) {
    float fx = -sinf(yw), fz = -cosf(yw), rx = cosf(yw), rz = -sinf(yw);
    float x = ox + rx * lx + fx * lz, y = oy + ly, z = oz + rz * lx + fz * lz;
    /* govde parcalari koyu gok onunde secilsin diye (boyut karartmasi uygulanmadan) biraz aydinlatilir */
    if (!glow) { r = r * 8 / 5 + 6; g = g * 8 / 5 + 4; b = b * 8 / 5 + 10; }
    if (glow) ebox(x, y, z, hx, hy, hz, yw, r, g, b);
    else { int d_ = cur_dim; cur_dim = 0; box(x, y, z, hx, hy, hz, yw, r, g, b); cur_dim = d_; }
}
static void draw_devil_head(void) {
    float yw = dev.hyaw, ox = dev.hx, oy = dev.hy, oz = dev.hz;
    float op = clampf(0.12f + dev.roar * 0.88f + 0.1f * sinf(gt * 1.1f), 0, 1);
    float pulse = 0.5f + 0.5f * sinf(gt * 3.0f);
    if (dev.hs == HS_FLY) op = 0.8f + 0.2f * sinf(gt * 18.0f);                  /* agzi acik: yemeye geliyor */
    else if (dev.hs == HS_CHARGE) op = clampf(dev.ht / HEAD_CHARGE_T, 0, 1);
    else if (dev.hs == HS_STUN) op = 0.45f;
    /* goz rengi: normal kirmizi; sarj: yanip soner; vurulabilir: beyaz; sersem: soluk mavi; hizli: turuncu */
    int er = 255, eg = 30 + (int)(40 * pulse), eb = 20;
    float hdx = dev.hx - pl.x, hdy = dev.hy - (pl.y + eyeH + HEAD_DROP), hdz = dev.hz - pl.z;
    if (dev.hs == HS_CHARGE && sinf(dev.ht * dev.ht * 18.0f) > 0) { eg = 220; eb = 60; }
    else if (dev.hs == HS_FLY && sqrtf(hdx * hdx + hdy * hdy + hdz * hdz) < HEAD_FRONT + HEAD_REACH) { eg = 255; eb = 235; }
    else if (dev.hs == HS_STUN) { er = 90; eg = 120 + (int)(60 * pulse); eb = 255; }
    else if (dev.boost > 0) { eg = 110 + (int)(60 * pulse); eb = 10; }
    if (dev.hurt > 0 && dev.hhand == 2) { er = 255; eg = eb = 255; }
#define DP(lx, ly, lz, hx, hy, hz, r, g, b, gl) dpart(ox, oy, oz, yw, lx, ly, lz, hx, hy, hz, r, g, b, gl)
    DP(0, 0, 0, 13, 13, 11, 22, 18, 28, 0);                          /* kafatasi */
    DP(0, 15.2f, -1, 10, 2.4f, 8, 17, 13, 22, 0);                    /* tepe */
    DP(0, 4.8f, 10.6f, 13.3f, 2.2f, 2.0f, 12, 9, 17, 0);             /* kalin kas */
    DP(0, -15, -2, 8, 6, 6, 8, 6, 12, 0);                            /* siste donen boyun */
    DP(0, -23, -3, 5, 4, 4, 5, 4, 8, 0);
    for (int s = -1; s <= 1; s += 2) {
        DP(s * 10.5f, -7.5f, 8.0f, 3.0f, 5.0f, 3.0f, 17, 13, 22, 0);          /* yanak kemigi */
        DP(s * 9.0f, 14.5f, -2, 2.4f, 3.0f, 2.4f, 38, 30, 46, 0);              /* boynuz: taban, orta, uc */
        DP(s * 11.5f, 19.0f, -3, 1.8f, 3.2f, 1.8f, 38, 30, 46, 0);
        DP(s * 14.0f, 24.0f, -4, 1.1f, 3.6f, 1.1f, 46, 36, 56, 0);
        DP(s * 14.0f, 27.8f, -4, 0.5f, 0.6f, 0.5f, 255, 60, 40, 1);            /* boynuz ucu: kor gibi */
        DP(s * 7.8f, 4.2f, 11.2f, 3.0f, 0.9f, 0.3f, er, eg, eb, 1); /* gozler: parlayan yarik */
        DP(s * 5.0f, 3.1f, 11.2f, 2.2f, 0.8f, 0.3f, er, eg, eb, 1);
    }
    float jy = -11.5f - op * 8.0f;
    DP(0, -7.5f - op * 4.0f, 10.5f, 9.0f, 3.5f, 0.4f, 6, 2, 6, 0);                       /* agiz boslugu */
    if (op > 0.05f) DP(0, -6.5f - op * 3.6f, 10.9f, 8.5f, 0.6f + op * 3.4f, 0.3f, 190, 35, 15, 1); /* icerideki kor isigi */
    DP(0, jy, 7.0f, 10.5f, 2.6f, 7.0f, 20, 16, 26, 0);                                   /* alt cene */
    for (int i = -3; i <= 3; i++) {
        DP(i * 2.4f, -4.8f, 11.2f, 0.55f, 1.8f, 0.5f, 150, 142, 140, 1);                  /* ust disler */
        DP(i * 2.4f, jy + 3.3f, 10.6f, 0.55f, 1.5f, 0.5f, 150, 142, 140, 1);              /* alt disler */
    }
#undef DP
}
static void draw_devil_hand(int h) {
    float yw = dev.yaw, side = h ? 1.0f : -1.0f;
    float ox = dev.h[h][0], oy = dev.h[h][1], oz = dev.h[h][2];
    float pulse = 0.5f + 0.5f * sinf(gt * 6.0f + h);
    int fl = (dev.hurt > 0 && dev.hhand == h) ? 1 : 0;               /* vurulunca el kizarir */
#define DP(lx, ly, lz, hx, hy, hz, r, g, b, gl) dpart(ox, oy, oz, yw, lx, ly, lz, hx, hy, hz, fl ? 255 : (r), fl ? (g) / 3 : (g), fl ? (b) / 3 : (b), gl)
    if (dev.atk == 3 && dev.hand == h && dev.at <= 3.2f && !dev.dead)  /* yerde yatan el: avucta parlayan zayif nokta */
        DP(0, 2.8f, -1, 4.0f, 0.3f, 4.0f, 255, 70 + (int)(150 * pulse), 40, 1);
    else
        DP(0, 2.8f, -1, 3.0f, 0.2f, 3.0f, 95, 14, 26, 1);
    DP(0, 0, 0, 6.5f, 2.0f, 7.5f, 24, 19, 30, 0);                    /* avuc */
    DP(0, 1.9f, -1, 5.5f, 0.6f, 6.0f, 16, 12, 22, 0);
    DP(0, 0, -10, 4.2f, 3.2f, 3.0f, 14, 10, 20, 0);                  /* bilek */
    DP(0, 0, -15, 3.0f, 2.4f, 3.0f, 10, 7, 14, 0);
    for (int i = 0; i < 4; i++) {
        float x = -4.9f + i * 3.25f, ln = (i == 1 || i == 2) ? 1.0f : 0.85f;
        DP(x, -0.4f, 10.5f * ln, 1.3f, 1.5f, 4.2f * ln, 26, 21, 33, 0);       /* parmak eklemleri */
        DP(x, -1.4f, 16.0f * ln, 1.15f, 1.3f, 3.2f * ln, 22, 17, 28, 0);
        DP(x, -2.2f, 20.0f * ln + 1.0f, 0.55f, 0.6f, 1.6f, 255, 60 + (int)(100 * pulse), 40, 1); /* parlayan pence */
    }
    DP(side * 8.0f, -0.4f, 3.5f, 1.8f, 1.7f, 3.8f, 26, 21, 33, 0);   /* bas parmak */
    DP(side * 8.0f, -1.4f, 8.0f, 0.6f, 0.6f, 1.6f, 255, 60, 40, 1);
#undef DP
}
static void draw_devil(void) {
    if (cur_dim != 3 || !dev.on) return;
    float sfar = cam.far; cam.far = 260.0f;  /* Seytan uzaktan da cizilsin */
    sceGuDisable(GU_FOG);
    baton = 1;
    if (in_view(dev.hx, dev.hy, dev.hz, 45.0f)) draw_devil_head();
    for (int h = 0; h < 2; h++)
        if (in_view(dev.h[h][0], dev.h[h][1], dev.h[h][2], 28.0f)) draw_devil_hand(h);
    if (dev.atk == 1 || dev.atk == 2) { /* yerdeki kirmizi halka: el nereye inecek */
        float pulse = 0.5f + 0.5f * sinf(gt * (dev.atk == 2 ? 40.0f : 14.0f));
        for (int i = 0; i < 14; i++) {
            float a = i * (2 * PI / 14);
            ebox(dev.ax + cosf(a) * 4.8f, dev.gy + 0.12f, dev.az + sinf(a) * 4.8f, 0.9f, 0.05f, 0.9f, 0, 255, 40 + (int)(60 * pulse), 30);
        }
        ebox(dev.ax, dev.gy + 0.12f, dev.az, 1.2f, 0.05f, 1.2f, 0, 255, 40 + (int)(60 * pulse), 30);
    }
    bat_flush(); baton = 0;
    sceGuEnable(GU_FOG); cam.far = sfar;
}
static void item_sprite(float cx, float cy, float cz, float hs, float yw, int tile) {
    V3 *v = sceGuGetMemory(6 * sizeof(V3));
    float sn = sinf(yw), cs = cosf(yw), ax = cs * hs, az = -sn * hs;
    static const int T[6] = {0, 1, 2, 0, 2, 3};
    float px[4] = {cx - ax, cx + ax, cx + ax, cx - ax}, py[4] = {cy - hs, cy - hs, cy + hs, cy + hs};
    float pz[4] = {cz - az, cz + az, cz + az, cz - az}, uu[4] = {0, 1, 1, 0}, vv[4] = {1, 1, 0, 0};
    for (int t = 0; t < 6; t++) {
        int k = T[t];
        tile_uv(tile, uu[k], vv[k], &v[t].u, &v[t].v);
        v[t].c = cur_dim ? RGBA(130, 105, 170, 255) : 0xFFFFFFFF; v[t].x = px[k]; v[t].y = py[k]; v[t].z = pz[k];
    }
    sceGumDrawArray(GU_TRIANGLES, VT3, 6, 0, v);
}
static void draw_items(void) {
    sceGuEnable(GU_TEXTURE_2D);
    for (int i = 0; i < MAXITEM; i++) {
        Item *it = &items[i];
        if (!it->alive || !in_view(it->e.x, it->e.y, it->e.z, 0.6f)) continue;
        float bob = sinf(gt * 3 + i) * 0.05f;
        if (!flat_icon(it->id)) {
            box_id = it->id;
            box(it->e.x, it->e.y + 0.2f + bob, it->e.z, 0.14f, 0.14f, 0.14f, gt * 2, 255, 255, 255);
            box_id = 0;
        } else {
            int t = flat_tile(it->id);
            item_sprite(it->e.x, it->e.y + 0.28f + bob, it->e.z, 0.22f, gt * 2, t);
            item_sprite(it->e.x, it->e.y + 0.28f + bob, it->e.z, 0.22f, gt * 2 + 1.5708f, t);
        }
    }
    sceGuDisable(GU_TEXTURE_2D);
}
static void draw_fallers(void) {
    sceGuEnable(GU_TEXTURE_2D);
    for (int i = 0; i < MAXFALL; i++) {
        Fall *f = &fallers[i];
        if (!f->on || !in_view(f->x + .5f, f->y + .5f, f->z + .5f, 1.0f)) continue;
        box_id = f->id;
        box(f->x + .5f, f->y + .5f, f->z + .5f, .499f, .499f, .499f, 0, 255, 255, 255);
    }
    box_id = 0;
    sceGuDisable(GU_TEXTURE_2D);
}
/* ---- magara kapisi: kapsul bicimli aciklik, batan tas kapi, catlaklar, sarmasiklar, kara portal ---- */
static void slab(float x0, float y0, float z0, float x1, float y1, float z1, int r, int g, int b) {
    box((x0 + x1) * .5f, (y0 + y1) * .5f, (z0 + z1) * .5f, (x1 - x0) * .5f, (y1 - y0) * .5f, (z1 - z0) * .5f, 0, r, g, b);
}
/* z duzleminde (x0,y0)-(x1,y1) arasinda w kalinliginda serit */
static void ribbon(float x0, float y0, float x1, float y1, float z, float w, u32 col) {
    V3 *v = vbuf(6);
    float dx = x1 - x0, dy = y1 - y0, l = sqrtf(dx * dx + dy * dy) + 0.0001f;
    float nx = -dy / l * w * .5f, ny = dx / l * w * .5f;
    dx *= w * .3f / l; dy *= w * .3f / l; /* eklemler kapansin */
    x0 -= dx; y0 -= dy; x1 += dx; y1 += dy;
    float px[4] = {x0 + nx, x1 + nx, x1 - nx, x0 - nx}, py[4] = {y0 + ny, y1 + ny, y1 - ny, y0 - ny};
    static const int T[6] = {0, 1, 2, 0, 2, 3};
    for (int i = 0; i < 6; i++) { int k = T[i]; v[i].u = v[i].v = 0; v[i].c = col; v[i].x = px[k]; v[i].y = py[k]; v[i].z = z; }
    vdraw(v, 6);
}
static void path(float ox, float oy, float z, const float *p, int n, float w, u32 col) {
    for (int i = 0; i + 1 < n; i++) ribbon(ox + p[i * 2], oy + p[i * 2 + 1], ox + p[i * 2 + 2], oy + p[i * 2 + 3], z, w, col);
}
/* kapsulun h yuksekligindeki yari genisligi (aciklik 3 x 5) */
static float capsule_w(float h) {
    if (h < 0.6f) return 0.9f + sqrtf(fmaxf(0, 0.36f - (0.6f - h) * (0.6f - h)));
    if (h > 3.5f) return sqrtf(fmaxf(0, 2.25f - (h - 3.5f) * (h - 3.5f)));
    return 1.5f;
}
static void draw_cave(void) {
    if (!cave.on || cur_dim == 2 || cur_dim == 3) return;
    float cx = cave.x + 0.5f, fy = (float)cave.y, F = cave.z + 1.0f;
    if (!in_view(cx, fy + 4, F - 1.5f, 9.5f)) return;
    float dx = pl.x - cx, dz = pl.z - F;
    if (dx * dx + dz * dz > (cam.far + 8) * (cam.far + 8)) return;
    int dk = cur_dim, opening = !dk && cave.state == 1, closed = !dk && cave.state == 0;
    baton = 1;
    /* kara portal: sis uygulanmaz ki tam siyah gorunsun */
    if (dk || cave.state) {
        float pz = cave.z - 3 + 0.08f;
        sceGuDisable(GU_FOG);
        for (int i = 0; i < 20; i++) {
            float w = capsule_w(i * 0.25f + 0.125f);
            ribbon(cx - w, fy + i * 0.25f + 0.125f, cx + w, fy + i * 0.25f + 0.125f, pz, 0.26f, RGBA(0, 0, 0, 255));
        }
        for (int i = 0; i < 34; i++) { /* yavasca donen mor kivilcimlar */
            float ph = i * 0.37f - gt * 0.22f;
            float rr = 0.12f + (ph - floorf(ph)) * 1.05f; /* 0.12 .. 1.17 */
            float a = i * 2.4f + gt * (0.5f + 0.5f / rr);
            float x = cx + cosf(a) * rr, y = fy + 2.45f + sinf(a) * rr * 1.75f;
            int c = (int)(40 + 110 * (1.2f - rr));
            ribbon(x, y, x - sinf(a) * 0.22f, y + cosf(a) * 0.38f, pz + 0.03f, 0.07f, RGBA(c * 2 / 3, c / 8, c, 255));
        }
        for (int side = -1; side <= 1; side += 2)
            for (int i = 0; i < 20; i++)
                ribbon(cx + side * capsule_w(i * 0.25f + 0.001f), fy + i * 0.25f, cx + side * capsule_w(i * 0.25f + 0.249f), fy + i * 0.25f + 0.25f,
                       pz + 0.05f, 0.1f, RGBA(70 + (int)(30 * sinf(gt * 3 + i)), 20, 110, 255));
        bat_flush();
        sceGuEnable(GU_FOG);
    }
    /* cerceve: aciklik koseleri kapsul bicimine yuvarlanir */
    bat_flush();
    sceGuEnable(GU_TEXTURE_2D); box_tile = T_FRAME;
    for (int i = 0; i < 20; i++) {
        float h = i * 0.25f, w = capsule_w(h + 0.125f);
        if (w > 1.47f) continue;
        slab(cx - 1.5f, fy + h, F - 0.5f, cx - w, fy + h + 0.25f, F - 0.02f, 215, 215, 220);
        slab(cx + w, fy + h, F - 0.5f, cx + 1.5f, fy + h + 0.25f, F - 0.02f, 215, 215, 220);
    }
    /* dikdortgen dis pervaz */
    slab(cx - 2.62f, fy, F - 0.05f, cx - 2.22f, fy + 5.8f, F + 0.16f, 190, 192, 200);
    slab(cx + 2.22f, fy, F - 0.05f, cx + 2.62f, fy + 5.8f, F + 0.16f, 190, 192, 200);
    slab(cx - 2.62f, fy + 5.8f, F - 0.05f, cx + 2.62f, fy + 6.2f, F + 0.18f, 205, 207, 214);
    box_tile = T_ROCK; /* kapi dibindeki kucuk taslar */
    box(cx - 2.75f, fy + 0.18f, F + 0.38f, 0.24f, 0.18f, 0.22f, 0.5f, 205, 205, 205);
    box(cx - 2.25f, fy + 0.10f, F + 0.55f, 0.13f, 0.10f, 0.14f, 1.1f, 175, 175, 175);
    box(cx + 2.6f, fy + 0.15f, F + 0.42f, 0.2f, 0.15f, 0.18f, 0.9f, 190, 190, 190);
    box(cx + 3.15f, fy + 0.08f, F + 0.3f, 0.1f, 0.08f, 0.11f, 0.2f, 160, 160, 160);
    bat_flush();
    box_tile = -1; sceGuDisable(GU_TEXTURE_2D);
    /* kapsul kenari: koyu dudak; elmas konunca camgobegi parlar */
    float glow = opening ? clampf(cave.t / 0.8f, 0, 1) * clampf((GATE_T - cave.t) / 1.0f, 0, 1) : 0;
    u32 lip = dk ? RGBA(34, 10, 52, 255) : RGBA((int)lerp(44, 90, glow), (int)lerp(46, 235, glow), (int)lerp(52, 235, glow), 255);
    for (int side = -1; side <= 1; side += 2)
        for (int i = 0; i < 20; i++)
            ribbon(cx + side * (capsule_w(i * 0.25f + 0.001f) + 0.07f), fy + i * 0.25f, cx + side * (capsule_w(i * 0.25f + 0.249f) + 0.07f), fy + i * 0.25f + 0.25f, F + 0.012f, 0.18f, lip);
    if (!dk && cave.state < 2) { /* tas kapi: elmas konduktan 1 sn sonra yere gomulur */
        float p = opening ? clampf((cave.t - 1.0f) / (GATE_T - 1.4f), 0, 1) : 0;
        float sink = sm(p) * 5.1f, jig = opening && p > 0 && p < 1 ? sinf(gt * 55) * 0.025f : 0;
        for (int i = 0; i < 20; i++) {
            float h = i * 0.25f, w = capsule_w(h + 0.125f) - 0.01f, y0 = fy + h - sink, y1 = y0 + 0.25f;
            if (y1 <= fy + 0.01f) continue;
            if (y0 < fy) y0 = fy;
            int s = 56 + ((i * 5) % 3) * 5;
            slab(cx - w + jig, y0, F - 0.45f, cx + w + jig, y1, F - 0.28f, s, s, s + 7);
            float iw = (h > 0.4f && h < 4.5f) ? w * 0.62f - (h > 3.6f ? (h - 3.6f) * 0.4f : 0) : 0;
            if (iw > 0.05f) { /* ortadaki karanlik oval */
                ribbon(cx - iw + jig, (y0 + y1) * .5f, cx + iw + jig, (y0 + y1) * .5f, F - 0.27f, y1 - y0, RGBA(13, 13, 17, 255));
                if (h > 0.9f && h < 3.8f) {
                    ribbon(cx - 0.24f + jig, y0, cx - 0.24f + jig, y1, F - 0.262f, 0.07f, RGBA(34, 36, 44, 255));
                    ribbon(cx + 0.26f + jig, y0, cx + 0.26f + jig, y1, F - 0.262f, 0.07f, RGBA(34, 36, 44, 255));
                }
            }
        }
    }
    /* catlaklar (cizimdeki gibi iki yanda dallanan) */
    static const float C1[] = {-2.7f,5.6f, -3.3f,5.1f, -3.1f,4.4f, -3.9f,3.9f, -3.7f,3.0f};
    static const float C2[] = {-3.3f,5.1f, -4.2f,5.5f, -4.6f,6.3f};
    static const float C3[] = {2.7f,5.9f, 3.5f,6.6f, 3.2f,7.4f, 4.0f,8.0f};
    static const float C4[] = {2.7f,3.9f, 3.6f,3.5f, 3.4f,2.8f, 4.5f,2.3f, 4.3f,1.5f};
    static const float C5[] = {3.6f,3.5f, 4.4f,4.2f, 5.2f,4.0f};
    static const float C6[] = {-3.1f,4.4f, -2.7f,3.6f, -3.0f,2.7f, -2.7f,1.9f};
    u32 ck = dk ? RGBA(0, 0, 0, 255) : RGBA(20, 20, 24, 255);
    path(cx, fy, F + 0.02f, C1, 5, 0.09f, ck); path(cx, fy, F + 0.02f, C2, 3, 0.06f, ck);
    path(cx, fy, F + 0.02f, C3, 4, 0.08f, ck); path(cx, fy, F + 0.02f, C4, 5, 0.09f, ck);
    path(cx, fy, F + 0.02f, C5, 3, 0.06f, ck); path(cx, fy, F + 0.02f, C6, 4, 0.07f, ck);
    static const float B1[] = {-5.4f,1.7f, -4.8f,1.2f, -5.0f,0.6f, -4.4f,0.1f};
    static const float B2[] = {-4.8f,1.2f, -4.1f,1.4f};
    path(cx, fy, F + 2.02f, B1, 4, 0.07f, ck); path(cx, fy, F + 2.02f, B2, 2, 0.05f, ck);
    /* ince sarmasiklar */
    static const float S1[] = {-3.0f,8.2f, -2.75f,7.1f, -3.15f,6.1f, -2.9f,5.0f, -3.05f,4.1f, -2.8f,3.1f};
    static const float S2[] = {-4.0f,7.4f, -3.6f,6.6f, -3.75f,5.8f};
    static const float S3[] = {2.9f,5.2f, 3.15f,4.4f, 2.95f,3.5f, 3.2f,2.6f};
    static const float S4[] = {-0.9f,7.3f, -0.4f,6.8f, -0.55f,6.25f};
    u32 vg = dk ? RGBA(96, 30, 140, 255) : RGBA(86, 168, 70, 255);
    const float *SS[4] = {S1, S2, S3, S4};
    static const int SN_[4] = {6, 3, 4, 3};
    for (int s = 0; s < 4; s++) {
        path(cx, fy, F + 0.05f + s * 0.003f, SS[s], SN_[s], 0.085f, vg);
        for (int i = 1; i < SN_[s]; i++) { /* yapraklar */
            float x = cx + SS[s][i * 2], y = fy + SS[s][i * 2 + 1], d = (i & 1) ? 0.26f : -0.26f;
            ribbon(x, y, x + d, y - 0.12f, F + 0.065f, 0.13f, vg);
        }
    }
    /* sagdaki kalin sarkan sarmasik ilmegi */
    static const float V1[] = {3.3f,9.2f, 3.1f,7.8f, 3.35f,6.5f, 3.95f,5.7f, 4.8f,5.75f, 5.45f,6.5f, 5.75f,7.7f, 5.5f,9.0f};
    static const float V2[] = {4.4f,5.7f, 4.05f,4.5f, 3.5f,3.3f, 3.45f,2.0f, 3.85f,1.15f, 4.55f,0.95f, 5.1f,1.55f, 5.15f,2.7f, 4.75f,3.8f, 4.1f,4.55f};
    u32 vd = dk ? RGBA(48, 10, 78, 255) : RGBA(50, 112, 40, 255), vl = dk ? RGBA(112, 40, 160, 255) : RGBA(88, 176, 64, 255);
    path(cx, fy, F + 0.20f, V1, 8, 0.52f, vd); path(cx, fy, F + 0.23f, V1, 8, 0.30f, vl);
    path(cx, fy, F + 0.26f, V2, 10, 0.44f, vd); path(cx, fy, F + 0.29f, V2, 10, 0.24f, vl);
    if (closed) { /* elmasin konacagi yer: yerde soluk parlayan kare */
        int c = (int)(150 + 80 * sinf(gt * 3));
        slab(cx - 0.26f, fy + 0.005f, cave.z + 4.24f, cx + 0.26f, fy + 0.025f, cave.z + 4.76f, c / 3, c, c);
    }
    if (opening && cave.t < 2.0f) { /* konan elmas yukselip soner */
        float k = cave.t / 2.0f, hs = 0.17f * (1 - k * k) + 0.02f;
        box(cx, fy + 0.35f + k * 0.9f, cave.z + 4.5f, hs, hs, hs, gt * 4, 110, 245, 240);
        box(cx, fy + 0.35f + k * 0.9f, cave.z + 4.5f, hs * .7f, hs * 1.5f, hs * .7f, -gt * 3, 200, 255, 255);
    }
    bat_flush();
    baton = 0;
}
static void draw_ptnt(void) {
    for (int i = 0; i < MAXPTNT; i++) {
        PTnt *p = &ptnts[i];
        if (!p->on || !in_view(p->e.x, p->e.y + 0.5f, p->e.z, 1.0f)) continue;
        int blink = ((int)(p->fuse * 5.0f)) & 1;
        float sc = 0.49f + (p->fuse < 1.0f ? (1.0f - p->fuse) * 0.04f : 0.0f);
        sceGuEnable(GU_TEXTURE_2D);
        box_id = TNT;
        box(p->e.x, p->e.y + 0.49f, p->e.z, sc, sc, sc, 0, 255, 255, 255);
        box_id = 0;
        sceGuDisable(GU_TEXTURE_2D);
        if (blink) {
            sceGuEnable(GU_BLEND); box_alpha = 170;
            box(p->e.x, p->e.y + 0.49f, p->e.z, sc + 0.01f, sc + 0.01f, sc + 0.01f, 0, 255, 255, 255);
            box_alpha = 255; sceGuDisable(GU_BLEND);
        }
    }
}
static void draw_particles(void) {
    sceGuEnable(GU_TEXTURE_2D);
    for (int i = 0; i < MAXPART; i++) {
        Part *p = &parts[i];
        if (!p->on || !in_view(p->x, p->y, p->z, 0.2f)) continue;
        box_id = p->id;
        box(p->x, p->y, p->z, 0.07f, 0.07f, 0.07f, p->life * 6, 255, 255, 255);
    }
    box_id = 0;
    sceGuDisable(GU_TEXTURE_2D);
}
/* gok cisimleri: dunya yonunu ekrana yansitir */
static void sky_dot(float x, float y, float z, int s, u32 col) {
    float d = x * cam.f[0] + y * cam.f[1] + z * cam.f[2];
    if (d < 0.2f || y < -0.05f) return;
    float h = (x * cam.r[0] + z * cam.r[2]) / (d * cam.th), v = (x * cam.u[0] + y * cam.u[1] + z * cam.u[2]) / (d * cam.tv);
    if (fabsf(h) > 1.1f || fabsf(v) > 1.1f) return;
    rect((int)(SCR_W / 2 * (1 + h)) - s, (int)(SCR_H / 2 * (1 - v)) - s, s * 2, s * 2, col);
}
static void draw_clouds(void) {
    int c = (int)(255 * (0.35f + 0.65f * dayf));
    for (int j = 0; j < 9; j++) for (int i = 0; i < 9; i++) {
        if (hf(i, 91, j) < 0.5f) continue;
        float x = -80.0f + fmodf(i * 32.0f + gt * 1.5f, 288.0f);
        float z = -80.0f + j * 32.0f;
        if (!in_view(x, WY + 6.0f, z, 20.0f)) continue;
        box(x, WY + 6.0f, z, 10 + hf(i, 92, j) * 6, 1.2f, 7 + hf(i, 93, j) * 6, 0, c, c, c);
    }
}
static void outline(int x, int y, int z) {
    float q[6];
    block_box(gb(x, y, z), q);
    V3 *v = sceGuGetMemory(24 * sizeof(V3));
    static const int E[12][2] = {{0,1},{2,3},{4,5},{6,7},{0,2},{1,3},{4,6},{5,7},{0,4},{1,5},{2,6},{3,7}};
    int k = 0;
    for (int e = 0; e < 12; e++) for (int j = 0; j < 2; j++) {
        int i = E[e][j];
        v[k].u = v[k].v = 0;
        v[k].c = RGBA(0, 0, 0, 255);
        v[k].x = x + ((i & 1) ? q[3] + 0.003f : q[0] - 0.003f);
        v[k].y = y + ((i & 2) ? q[4] + 0.003f : q[1] - 0.003f);
        v[k].z = z + ((i & 4) ? q[5] + 0.003f : q[2] - 0.003f);
        k++;
    }
    sceGumDrawArray(GU_LINES, VT3, 24, 0, v);
}
/* ---------------- HUD ---------------- */
/* DIKKAT: 2D (TRANSFORM_2D) cizimde doku koordinatlari 0..1 degil PIKSEL (texel) cinsindendir */
static void sprite_uv(int x, int y, int w, int h, float u0, float v0, float u1, float v1, u32 col) {
    flush2d();
    V2T *m = (V2T *)sceGuGetMemory(2 * sizeof(V2T));
    m[0].u = u0; m[0].v = v0; m[0].c = col; m[0].x = x;     m[0].y = y;     m[0].z = 0; m[0].pad = 0;
    m[1].u = u1; m[1].v = v1; m[1].c = col; m[1].x = x + w; m[1].y = y + h; m[1].z = 0; m[1].pad = 0;
    sceGuEnable(GU_TEXTURE_2D);
    sceGuDrawArray(GU_SPRITES, GU_TEXTURE_32BITF | GU_COLOR_8888 | GU_VERTEX_16BIT | GU_TRANSFORM_2D, 2, 0, m);
    sceGuDisable(GU_TEXTURE_2D);
}
/* atlas karosu */
static void tspr(int x, int y, int w, int h, int tile, u32 col) {
    float u0 = (float)((tile & 7) * 16), v0 = (float)((tile >> 3) * 16);
    sprite_uv(x, y, w, h, u0, v0, u0 + 16, v0 + 16, col);
}
/* envanter ikonu */
static void icon(int x, int y, int s, u8 id) {
    if (!id || id >= NB) return;
    float u0 = (float)((id % 8) * 32), v0 = (float)((id / 8) * 32);
    bind_icons();
    sprite_uv(x, y, s, s, u0, v0, u0 + ICO, v0 + ICO, 0xFFFFFFFF);
    bind_atlas();
}
/* dondurulebilen dokulu dortgen (eldeki alet animasyonu icin) */
static void tquad(float cx, float cy, float w, float h, float ang, int tile, u32 col) {
    flush2d();
    V2T *m = (V2T *)sceGuGetMemory(6 * sizeof(V2T));
    float cs = cosf(ang), sn = sinf(ang), hx = w * 0.5f, hy = h * 0.5f;
    static const float QX[4] = {-1, 1, 1, -1}, QY[4] = {-1, -1, 1, 1}, QU[4] = {0, 1, 1, 0}, QV[4] = {0, 0, 1, 1};
    static const int T[6] = {0, 1, 2, 0, 2, 3};
    float u0 = (float)((tile & 7) * 16), v0 = (float)((tile >> 3) * 16);
    for (int t = 0; t < 6; t++) {
        int k = T[t];
        float x = QX[k] * hx, y = QY[k] * hy;
        m[t].u = u0 + QU[k] * 16; m[t].v = v0 + QV[k] * 16;
        m[t].c = col; m[t].x = (short)(cx + x * cs - y * sn); m[t].y = (short)(cy + x * sn + y * cs); m[t].z = 0; m[t].pad = 0;
    }
    sceGuEnable(GU_TEXTURE_2D);
    sceGuDrawArray(GU_TRIANGLES, GU_TEXTURE_32BITF | GU_COLOR_8888 | GU_VERTEX_16BIT | GU_TRANSFORM_2D, 6, 0, m);
    sceGuDisable(GU_TEXTURE_2D);
}

/* birinci sahis el: blok ve bos kol 3 boyutlu, alet ve esyalar kalinlik verilmis sprite */
static void draw_hand(void) {
    float sw = sinf(swingP * PI), eq = equipT * equipT, bs = clampf(handSpd / 5.0f, 0, 1);
    float bx = sinf(bobT) * bs, by = fabsf(cosf(bobT)) * bs;
    u8 hid = inv[hot].id;
    float eat = eatT > 0 ? 1.0f : 0.0f;
    if (!hid || !flat_icon(hid)) {
        sceGuDepthMask(GU_FALSE);
        sceGuClear(GU_DEPTH_BUFFER_BIT);
        sceGuEnable(GU_DEPTH_TEST); sceGuDisable(GU_FOG); sceGuDisable(GU_BLEND);
        sceGumMatrixMode(GU_PROJECTION); sceGumLoadIdentity();
        sceGumPerspective(60.0f, 16.0f / 9.0f, 0.1f, 20.0f);
        sceGumMatrixMode(GU_VIEW); sceGumLoadIdentity();
        sceGumMatrixMode(GU_MODEL); sceGumLoadIdentity();
        int l = cur_dim ? (hid == GLOW ? 255 : 150) : (int)(255 * (0.55f + 0.45f * dayf));
        if (hid) {
            ScePspFVector3 p = {0.62f + bx * 0.025f - sw * 0.28f, -0.40f - by * 0.025f - eq * 0.6f + sw * 0.08f, -1.15f - sw * 0.2f};
            sceGumTranslate(&p);
            sceGumRotateX(0.28f - sw * 0.9f);
            sceGumRotateY(0.72f + sw * 0.5f);
            sceGuEnable(GU_TEXTURE_2D);
            box_id = hid;
            box(0, 0, 0, 0.165f, 0.165f, 0.165f, 0, l, l, l);
            box_id = 0;
            sceGuDisable(GU_TEXTURE_2D);
        } else {
            ScePspFVector3 p = {0.70f + bx * 0.03f - sw * 0.32f, -0.55f - by * 0.03f - eq * 0.6f + sw * 0.18f, -1.0f - sw * 0.15f};
            sceGumTranslate(&p);
            sceGumRotateX(0.55f - sw * 0.7f);
            sceGumRotateY(0.45f + sw * 0.4f);
            box(0, 0, -0.08f, 0.11f, 0.11f, 0.32f, 0, 205 * l / 255, 152 * l / 255, 112 * l / 255);
            box(0, 0, 0.36f, 0.115f, 0.115f, 0.14f, 0, 176 * l / 255, 80 * l / 255, 52 * l / 255);
        }
        sceGuDisable(GU_DEPTH_TEST); sceGuEnable(GU_BLEND);
        sceGuDepthMask(GU_FALSE);
    } else {
        int tile = flat_tile(hid);
        float px = SCR_W - 128 + bx * 4 - sw * 54 - eat * 90, py = SCR_H - 30 + by * 4 + eq * 90 - sw * 8 + eat * sinf(gt * 22) * 6;
        float ang = -0.12f - sw * 1.1f - eat * 0.5f, cs = cosf(ang), sn = sinf(ang);
        for (int k = 4; k >= 0; k--) { /* arkadaki koyu katmanlar kalinlik hissi verir */
            float ox = 40 + k * 1.6f, oy = -42 - k * 0.6f;
            u32 c = k ? RGBA(110, 110, 110, 255) : 0xFFFFFFFF;
            tquad(px + ox * cs - oy * sn, py + ox * sn + oy * cs, 96, 96, ang, tile, c);
        }
    }
}

#define SLOT_HOT 28
static void frame_box(int x, int y, int w, int h, int t, u32 c) {
    rect(x, y, w, t, c); rect(x, y + h - t, w, t, c);
    rect(x, y + t, t, h - 2 * t, c); rect(x + w - t, y + t, t, h - 2 * t, c);
}
static void slot_draw(int x, int y, int s, Slot *sl, int selected, int held) {
    rect(x, y, s, s, RGBA(40, 40, 44, 190));
    rect(x, y, s, 1, RGBA(15, 15, 18, 230)); rect(x, y, 1, s, RGBA(15, 15, 18, 230));
    rect(x, y + s - 1, s, 1, RGBA(170, 170, 180, 200)); rect(x + s - 1, y, 1, s, RGBA(170, 170, 180, 200));
    if (held) rect(x, y, s, s, RGBA(255, 200, 0, 120));
    if (sl->id) {
        icon(x + (s - ICO) / 2, y + (s - ICO) / 2, ICO, sl->id);
        int mxd = max_dur(sl->id);
        if (mxd && sl->d > 0) { /* dayaniklilik cubugu */
            float fr = (float)(mxd - sl->d) / mxd;
            u32 dc = fr > 0.5f ? RGBA(80, 230, 60, 255) : (fr > 0.25f ? RGBA(230, 200, 40, 255) : RGBA(230, 60, 40, 255));
            rect(x + 3, y + s - 5, s - 6, 2, RGBA(0, 0, 0, 255));
            rect(x + 3, y + s - 5, (int)((s - 6) * fr), 2, dc);
        }
        if (sl->n > 1 && !(mode == 0 && sl->n == 64)) {
            char b[8]; snprintf(b, sizeof(b), "%d", sl->n);
            ptext(x + s - 4 * (int)strlen(b) - 2, y + s - 7, 1, 0xFFFFFFFF, b);
        }
    }
    if (selected) frame_box(x - 2, y - 2, s + 4, s + 4, 2, 0xFFFFFFFF);
}
/* 7x7 piksel simge; half: yalnizca sol yari */
static void glyph7(int x, int y, const u8 *rows, u32 col, int half) {
    for (int r = 0; r < 7; r++)
        for (int k = 0; k < (half ? 4 : 7); k++)
            if (rows[r] & (64 >> k)) rect(x + k, y + r, 1, 1, col);
}
static void draw_hud(float fps) {
    static const u8 HEART[7] = {0x36, 0x7F, 0x7F, 0x7F, 0x3E, 0x1C, 0x08};
    static const u8 MEAT[7]  = {0x0E, 0x1F, 0x1F, 0x1F, 0x3E, 0x60, 0x60};
    static const u8 BUB[7]   = {0x1C, 0x22, 0x49, 0x41, 0x41, 0x22, 0x1C};
    if (state == ST_PLAY && hint) ctext(SCR_W / 2, SCR_H / 2 + 30, 2, 0xFFFFFFFF, hint);
    if (state == ST_PLAY && mobTag) ctext(SCR_W / 2, SCR_H / 2 - 34, 2, 0xFF5555FF, mobTag);
    if (state == ST_PLAY) {
        rect(SCR_W / 2 - 6, SCR_H / 2 - 1, 12, 2, RGBA(255, 255, 255, 200));
        rect(SCR_W / 2 - 1, SCR_H / 2 - 6, 2, 5, RGBA(255, 255, 255, 200));
        rect(SCR_W / 2 - 1, SCR_H / 2 + 1, 2, 5, RGBA(255, 255, 255, 200));
    }
    int hx = (SCR_W - 9 * SLOT_HOT) / 2, hy = SCR_H - SLOT_HOT - 3, hw = 9 * SLOT_HOT;
    for (int i = 0; i < 9; i++) slot_draw(hx + i * SLOT_HOT, hy, SLOT_HOT, &inv[i], 0, 0);
    frame_box(hx + hot * SLOT_HOT - 2, hy - 2, SLOT_HOT + 4, SLOT_HOT + 4, 2, 0xFFFFFFFF);
    if (nameT > 0 && inv[hot].id) ctext(SCR_W / 2, hy - 20 - (mode == 1 ? 12 : 0), 2, 0xFFFFFFFF, BI[inv[hot].id].n);
    if (mode == 1) {
        for (int i = 0; i < 10; i++) {
            int x = hx + i * 9, y = hy - 11;
            glyph7(x, y, HEART, RGBA(55, 8, 8, 230), 0);
            if (hp >= i * 2 + 2) glyph7(x, y, HEART, RGBA(230, 35, 35, 255), 0);
            else if (hp >= i * 2 + 1) glyph7(x, y, HEART, RGBA(230, 35, 35, 255), 1);
        }
        for (int i = 0; i < 10; i++) { /* aclik */
            int x = hx + hw - 8 - i * 9, y = hy - 11;
            glyph7(x, y, MEAT, RGBA(48, 30, 14, 230), 0);
            if (food >= i * 2 + 2) glyph7(x, y, MEAT, RGBA(212, 128, 46, 255), 0);
            else if (food >= i * 2 + 1) glyph7(x, y, MEAT, RGBA(212, 128, 46, 255), 1);
        }
        if (headW || airt < 10)
            for (int i = 0; i < (int)ceilf(airt); i++) glyph7(hx + hw - 8 - i * 9, hy - 20, BUB, RGBA(150, 200, 255, 240), 0);
    }
    if (brk_p > 0 && brk_x >= 0) {
        float need = break_time(gb(brk_x, brk_y, brk_z));
        if (need > 0) { rect(SCR_W / 2 - 20, SCR_H / 2 + 14, 40, 3, RGBA(0, 0, 0, 160)); rect(SCR_W / 2 - 20, SCR_H / 2 + 14, (int)(40 * clampf(brk_p / need, 0, 1)), 3, 0xFF00FF00); }
    }
    if (eatT > 0) { rect(SCR_W / 2 - 20, SCR_H / 2 + 22, 40, 3, RGBA(0, 0, 0, 160)); rect(SCR_W / 2 - 20, SCR_H / 2 + 22, (int)(40 * clampf(eatT / 1.6f, 0, 1)), 3, 0xFF33AAFF); }
    char b[96];
    int hh = (int)(dayT * 24 + 6) % 24, mm = (int)(dayT * 24 * 60) % 60;
    snprintf(b, sizeof(b), "X%d Y%d Z%d  %02d:%02d  FPS %d", (int)pl.x, (int)pl.y, (int)pl.z, hh, mm, (int)(fps + 0.5f));
    ptext(4, 4, 1, 0xFFFFFFFF, b);
    ptext(4, 12, 1, 0xFFAAFFAA, mode == 0 ? (flying ? "YARATICI - UCUYOR" : "YARATICI") : "HAYATTA KALMA");
    if (cur_dim) ptext(4, 28, 1, cur_dim == 2 ? 0xFF3366FF : (cur_dim == 3 ? 0xFFFF66CC : 0xFFDD77BB), cur_dim == 2 ? "ZIGHER BOYUTU" : (cur_dim == 3 ? "VOID" : "KARANLIK DUNYA"));
    if (showInfo) {
        int loaded = 0;
        for (int i = 0; i < NSEC; i++) loaded += sec[i].mem != NULL;
        snprintf(b, sizeof(b), "BOLUM: CIZILEN %d  BELLEKTE %d/%d  MESH %d KB", drawnSecs, loaded, NSEC, mesh_bytes / 1024);
        ptext(4, 20, 1, 0xFF66FFFF, b);
    }
    if (msgT > 0) ctext(SCR_W / 2, 40, 2, 0xFF55FFFF, msg);
}

enum { MN_RESUME, MN_MODE, MN_TIME, MN_DIST, MN_LOOK, MN_AUTOJUMP, MN_SOUND, MN_INFO, MN_HELP, MN_SAVE, MN_LOAD, MN_NEW, MN_QUIT, MN_COUNT };
static const char *MENU_N[MN_COUNT] = {"DEVAM ET", "OYUN MODU", "ZAMAN", "GORUS MESAFESI", "BAKIS HIZI",
    "OTOMATIK ZIPLA", "SES SEVIYESI", "BILGI GOSTERGESI", "KONTROLLER", "DUNYAYI KAYDET", "DUNYAYI YUKLE", "YENI DUNYA", "OYUNDAN CIK"};
static void draw_boss_hud(void) {
    if (cur_dim != 1 || !boss.on || boss.dead || boss.state < BS_ROAR) return;
    float f = clampf(boss.hp / BOSS_HP, 0, 1);
    int w = 220, x = (SCR_W - w) / 2, y = 16;
    ctext(SCR_W / 2, 4, 1, 0xFFFFFFFF, "KARA SHEERHA");
    rect(x - 2, y - 2, w + 4, 10, RGBA(0, 0, 0, 200));
    rect(x, y, w, 6, RGBA(60, 10, 10, 255));
    rect(x, y, (int)(w * f), 6, boss.phase2 ? RGBA(255, 110, 20, 255) : RGBA(220, 40, 30, 255));
    rect(x + w / 2, y - 2, 1, 10, RGBA(255, 255, 255, 120)); /* ikinci evre cizgisi */
}
static void draw_devil_hud(void) {
    if (cur_dim != 3 || !dev.on || dev.dead || dev.rise < 0.95f) return;
    float f = clampf(dev.hp / DEVIL_HP, 0, 1);
    int w = 240, x = (SCR_W - w) / 2, y = 16;
    ctext(SCR_W / 2, 4, 1, 0xFFFFFFFF, "KARA SEYTAN");
    rect(x - 2, y - 2, w + 4, 10, RGBA(0, 0, 0, 200));
    rect(x, y, w, 6, RGBA(50, 8, 30, 255));
    rect(x, y, (int)(w * f), 6, dev.phase2 ? RGBA(255, 90, 20, 255) : RGBA(190, 30, 150, 255));
    rect(x + w / 2, y - 2, 1, 10, RGBA(255, 255, 255, 120)); /* ikinci evre cizgisi */
    float d; int which;
    if ((dev.hs == HS_FLY || dev.hs == HS_STUN) && devil_ray(6.0f, &d, &which) && which == 2) /* nisan kafada ve menzilde */
        ctext(SCR_W / 2, 176, 2, 0xFF33FFFF, "R: VUR!");
}
static void draw_menu(void) {
    rect(0, 0, SCR_W, SCR_H, RGBA(0, 0, 0, 160));
    logo(SCR_W / 2, 8, 3, 0xFF55FF55);
    for (int i = 0; i < MN_COUNT; i++) {
        int y = 34 + i * 17;
        char b[64];
        const char *tt = MENU_N[i];
        if (i == MN_MODE) snprintf(b, sizeof(b), "%s: %s", tt, mode ? "HAYATTA KALMA" : "YARATICI");
        else if (i == MN_TIME) snprintf(b, sizeof(b), "%s: %s", tt, timeMode == 0 ? "DONGU" : (timeMode == 1 ? "GUNDUZ" : "GECE"));
        else if (i == MN_DIST) snprintf(b, sizeof(b), "%s: < %d >", tt, rdist);
        else if (i == MN_LOOK) snprintf(b, sizeof(b), "%s: < %d >", tt, lookSens);
        else if (i == MN_AUTOJUMP) snprintf(b, sizeof(b), "%s: %s", tt, autoJump ? "ACIK" : "KAPALI");
        else if (i == MN_SOUND) snprintf(b, sizeof(b), "%s: < %d >", tt, sndVol);
        else if (i == MN_INFO) snprintf(b, sizeof(b), "%s: %s", tt, showInfo ? "ACIK" : "KAPALI");
        else snprintf(b, sizeof(b), "%s", tt);
        if (i == menuSel) rect(SCR_W / 2 - 130, y - 3, 260, 16, RGBA(255, 255, 255, 60));
        ctext(SCR_W / 2, y, 2, i == menuSel ? 0xFF55FFFF : 0xFFFFFFFF, b);
    }
    ctext(SCR_W / 2, SCR_H - 9, 1, 0xFFAAAAAA, "D-PAD: SEC   A: ONAY   B: GERI");
}
static void draw_help(void) {
    rect(0, 0, SCR_W, SCR_H, RGBA(0, 0, 0, 215));
    ctext(SCR_W / 2, 10, 2, 0xFF55FF55, "KONTROLLER");
    static const char *L[] = {
        "SOL ANALOG: YURU    ILERI 2 KEZ: KOS", "SAG ANALOG: ETRAFA BAK", "A: ZIPLA (CIFT BAS: UCUS)    B: COMEL",
        "ZL: KOY / YE / ETKILESIM", "ZR: KIR / SALDIR", "Y: ENVANTER    X: ESYA AT",
        "+: MENU    L / R: ZL / ZR ILE AYNI", "D-PAD SOL/SAG: HOTBAR", "D-PAD YUKARI: KOSU    ASAGI: COMEL",
        "ENVANTERDE L / R: SEKME DEGISTIR",
        "ZL: MASA / OCAK / YATAK / SANDIK / KAPI (COMELIRKEN KOYAR)",
        "TARIM: CAPA ILE TARLA AC, TOHUM / HAVUC EK, YAKINA SU KOY",
        "UZUN CIMDEN TOHUM CIKAR.  3 BUGDAY = EKMEK",
        "KOVA: SU AL / DOK",
        "KAYIT: MENU > DUNYAYI KAYDET (SD: SWITCH/MINERCRAFT)",
        "IPUCU: DOGMA NOKTASI YAKININDA HARABELER VAR..."
    };
    for (int i = 0; i < 16; i++) ptext(30, 30 + i * 13, 1, 0xFFFFFFFF, L[i]);
    ctext(SCR_W / 2, SCR_H - 12, 1, 0xFFAAAAAA, "GERI: A VEYA B");
}

#define PAL_COLS 15
#define REC_ROWS 6
static void rec_part(int x, int y, u8 id, int n, int ok) {
    Slot sl = {id, 1, 0};
    slot_draw(x, y, 28, &sl, 0, 0);
    char b[8]; snprintf(b, sizeof(b), "%d", n);
    ptext(x + 32, y + 9, 2, ok ? 0xFFFFFFFF : 0xFF6666FF, b);
}
static void draw_recipes(int station) {
    char b[96];
    int r0 = recCur - REC_ROWS / 2;
    if (r0 > nrl - REC_ROWS) r0 = nrl - REC_ROWS;
    if (r0 < 0) r0 = 0;
    int bench = station == 1 || st_ok(1), furn = station == 2 || st_ok(2), free_ = mode == 0;
    for (int i = r0; i < r0 + REC_ROWS && i < nrl; i++) {
        const Rec *r = &REC[rlist[i]];
        int ha = free_ || count_item(r->a) >= r->an, hb = free_ || !r->b || count_item(r->b) >= r->bn;
        int sok = free_ || r->st == 0 || (r->st == 1 ? bench : furn);
        int y = 38 + (i - r0) * 31;
        rect(26, y - 1, 428, 30, i == recCur ? RGBA(255, 255, 255, 65) : RGBA(255, 255, 255, 16));
        rec_part(30, y, r->a, r->an, ha);
        if (r->b) { ptext(84, y + 9, 2, 0xFFAAAAAA, "+"); rec_part(98, y, r->b, r->bn, hb); }
        ptext(150, y + 9, 2, 0xFFAAAAAA, ">");
        rec_part(166, y, r->out, r->on, 1);
        u32 col = (ha && hb && sok) ? 0xFF55FF55 : ((ha && hb) ? 0xFF3399FF : 0xFF9999AA);
        ptext(224, y + 4, 2, col, BI[r->out].n);
        if (r->st && !station) ptext(224, y + 19, 1, sok ? 0xFFAAAAAA : 0xFF3399FF, r->st == 1 ? "CALISMA MASASI" : "OCAK");
    }
    const Rec *r = &REC[rlist[recCur]];
    if (free_) snprintf(b, sizeof(b), "YARATICI MOD: URETIM BEDAVA");
    else if (r->b) snprintf(b, sizeof(b), "SENDE: %s %d/%d   %s %d/%d", BI[r->a].n, count_item(r->a), r->an, BI[r->b].n, count_item(r->b), r->bn);
    else snprintf(b, sizeof(b), "SENDE: %s %d/%d", BI[r->a].n, count_item(r->a), r->an);
    ctext(SCR_W / 2, 232, 1, 0xFFFFFFFF, b);
    snprintf(b, sizeof(b), "TARIF %d / %d", recCur + 1, nrl);
    ctext(SCR_W / 2, 248, 1, 0xFF888888, b);
}
static void draw_craft(void) {
    rect(0, 0, SCR_W, SCR_H, RGBA(0, 0, 0, 180));
    ctext(SCR_W / 2, 6, 2, 0xFF55FFFF, craftSt == 1 ? "CALISMA MASASI" : "OCAK");
    ctext(SCR_W / 2, 24, 1, 0xFFAAAAAA, "YUKARI / ASAGI: TARIF   X: URET   O: KAPAT");
    draw_recipes(craftSt);
    if (msgT > 0) ctext(SCR_W / 2, 259, 1, 0xFF55FFFF, msg);
}
static void draw_chest(void) {
    rect(0, 0, SCR_W, SCR_H, RGBA(0, 0, 0, 185));
    ctext(SCR_W / 2, 5, 2, 0xFF55DDFF, "SANDIK");
    int x0 = (SCR_W - 9 * 30 + 2) / 2;
    const char *nm = NULL;
    for (int i = 0; i < 63 && open_ch >= 0; i++) {
        int row = i / 9, col = i % 9;
        int x = x0 + col * 30, y = row < 3 ? 20 + row * 30 : 122 + (row - 3) * 30 + (row == 6 ? 5 : 0);
        Slot *s = i < 27 ? &chests[open_ch].s[i] : &inv[vis_to_slot(i - 27)];
        slot_draw(x, y, 28, s, 0, 0);
        if (i == chest_cur) { frame_box(x - 2, y - 2, 32, 32, 2, 0xFFFFFFFF); if (s->id) nm = BI[s->id].n; }
    }
    ctext(SCR_W / 2, 112, 1, 0xFFAAAAAA, "ENVANTER");
    if (nm) ptext(6, 24, 1, 0xFF55FFFF, nm);
    ctext(SCR_W / 2, 252, 1, 0xFFFFFFFF, "A: YIGINI AKTAR   X: BIR TANE   B: KAPAT");
    if (msgT > 0) ctext(SCR_W / 2, 263, 1, 0xFF55FFFF, msg);
}
static void draw_inv(void) {
    char b[96];
    rect(0, 0, SCR_W, SCR_H, RGBA(0, 0, 0, 180));
    const char *t0 = mode == 0 ? "BLOKLAR" : "URETIM";
    rect(SCR_W / 2 - 110, 4, 105, 16, invTab == 0 ? RGBA(255,255,255,90) : RGBA(255,255,255,25));
    rect(SCR_W / 2 + 5, 4, 105, 16, invTab == 1 ? RGBA(255,255,255,90) : RGBA(255,255,255,25));
    ctext(SCR_W / 2 - 57, 8, 1, 0xFFFFFFFF, t0);
    ctext(SCR_W / 2 + 57, 8, 1, 0xFFFFFFFF, "ENVANTER");
    if (invTab == 1) {
        ctext(SCR_W / 2, 26, 1, 0xFFAAAAAA, "L / R: SEKME   A: TASI   X: BOL   B: KAPAT");
        for (int c = 0; c < 36; c++) {
            int row = c / 9, col = c % 9;
            int x = 96 + col * 32, y = 46 + row * 32 + (row == 3 ? 8 : 0);
            int s = vis_to_slot(c);
            slot_draw(x, y, 30, &inv[s], 0, s == invHeld);
        }
        int row = invCur / 9;
        frame_box(96 + (invCur % 9) * 32 - 2, 46 + row * 32 + (row == 3 ? 8 : 0) - 2, 34, 34, 2, 0xFFFFFFFF);
        int s = vis_to_slot(invCur);
        if (inv[s].id) {
            ctext(SCR_W / 2, 192, 2, 0xFFFFFF55, BI[inv[s].id].n);
            int mxd = max_dur(inv[s].id);
            if (mxd) { snprintf(b, sizeof(b), "DAYANIKLILIK %d/%d", mxd - inv[s].d, mxd); ctext(SCR_W / 2, 208, 1, 0xFFCCCCCC, b); }
        }
    } else if (mode == 0) {
        ctext(SCR_W / 2, 26, 1, 0xFFAAAAAA, "L / R: SEKME   A: HOTBARA AL   X: SONRAKI KUTU   B: KAPAT");
        int x0 = (SCR_W - PAL_COLS * 31 + 1) / 2;
        for (int i = 0; i < npal; i++) {
            Slot sl = {pal[i], 1, 0};
            slot_draw(x0 + (i % PAL_COLS) * 31, 40 + (i / PAL_COLS) * 31, 30, &sl, 0, 0);
        }
        frame_box(x0 + (palCur % PAL_COLS) * 31 - 2, 40 + (palCur / PAL_COLS) * 31 - 2, 34, 34, 2, 0xFFFFFFFF);
        ctext(SCR_W / 2, 204, 2, 0xFFFFFF55, BI[pal[palCur]].n);
        int hx = (SCR_W - 9 * SLOT_HOT) / 2;
        for (int i = 0; i < 9; i++) slot_draw(hx + i * SLOT_HOT, 232, SLOT_HOT, &inv[i], 0, 0);
        frame_box(hx + hot * SLOT_HOT - 2, 230, SLOT_HOT + 4, SLOT_HOT + 4, 2, 0xFFFFFFFF);
    } else {
        ctext(SCR_W / 2, 26, 1, 0xFFAAAAAA, "L / R: SEKME   YUKARI / ASAGI: TARIF   X: URET   O: KAPAT");
        draw_recipes(0);
    }
}

/* ---------------- bolum gorunurlugu ve yukleme ---------------- */
#define UNLOAD_SEC 1.5f      /* bu kadar sure gorulmeyen bolumun mesh'i silinir */
#define PLANT_DIST 46.0f     /* ot, cicek ve ekinlerin cizildigi bolum uzakligi */
#define BUDGET_NEW_US 10000  /* ekranda eksik bolum varken kare basina uretim suresi */
#define BUDGET_UPD_US 4000   /* yalnizca guncelleme gerekirken */
static unsigned short vlist[NSEC];
static int nvis, camsx, camsy, camsz;

static int sec_in_range(int sx, int sy, int sz) {
    float x0 = (float)(sx * CS), z0 = (float)(sz * CS);
    float dx = cam.ex < x0 ? x0 - cam.ex : (cam.ex > x0 + CS ? cam.ex - x0 - CS : 0);
    float dz = cam.ez < z0 ? z0 - cam.ez : (cam.ez > z0 + CS ? cam.ez - z0 - CS : 0);
    if (dx * dx + dz * dz > cam.far * cam.far) return 0;
    return box_in_view(x0, (float)(sy * CS), z0, (float)CS);
}
/* Kameranin bulundugu bolumden baslayip acik bosluklar boyunca yayilir:
 * arkadaki, gorus disindaki ve kapali magaralardaki bolumler listeye girmez. */
static void find_visible(void) {
    static unsigned short q[NSEC * 7 + 8];
    static u8 seen[NSEC]; /* bit 0..5: girilen yuz, bit 6: baslangic */
    int qh = 0, qt = 0;
    memset(seen, 0, sizeof(seen));
    nvis = 0;
    camsx = (int)floorf(cam.ex / CS); camsy = (int)floorf(cam.ey / CS); camsz = (int)floorf(cam.ez / CS);
    int inside = camsx >= 0 && camsx < NCX && camsz >= 0 && camsz < NCZ && camsy >= 0 && camsy < NSY;
    if (inside) {
        int s = SIDX(camsx, camsy, camsz);
        seen[s] = 64; vlist[nvis++] = s; q[qt++] = s * 8 + 6;
    } else {
        int top = camsy >= NSY;
        for (int sy = 0; sy < NSY; sy++) {
            if (top && sy != NSY - 1) continue;
            for (int sz = 0; sz < NCZ; sz++) for (int sx = 0; sx < NCX; sx++) {
                if (!sec_in_range(sx, sy, sz)) continue;
                int s = SIDX(sx, sy, sz), e = top ? 2 : 6;
                seen[s] = 1 << e; vlist[nvis++] = s; q[qt++] = s * 8 + e;
            }
        }
    }
    while (qh < qt) {
        int s = q[qh] / 8, e = q[qh] % 8;
        qh++;
        int sx = s % NCX, sz = (s / NCX) % NCZ, sy = s / (NCX * NCZ);
        if (sec[s].conn_dirty) calc_conn(s);
        for (int d = 0; d < 6; d++) {
            if (d == e) continue;
            /* kameraya dogru geri donulmez */
            if ((d == 0 && sx < camsx) || (d == 1 && sx > camsx) || (d == 2 && sy < camsy) ||
                (d == 3 && sy > camsy) || (d == 4 && sz < camsz) || (d == 5 && sz > camsz)) continue;
            if (e < 6 && !(sec[s].conn[e] & (1 << d))) continue;
            int nx = sx + FN[d][0], ny = sy + FN[d][1], nz = sz + FN[d][2];
            if (nx < 0 || ny < 0 || nz < 0 || nx >= NCX || ny >= NSY || nz >= NCZ) continue;
            int n = SIDX(nx, ny, nz), ne = d ^ 1;
            if (seen[n] & (1 << ne)) continue;
            if (!sec_in_range(nx, ny, nz)) continue;
            if (!seen[n]) vlist[nvis++] = n;
            seen[n] |= 1 << ne;
            q[qt++] = n * 8 + ne;
        }
    }
}
/* yalnizca gorunen bolumlerin mesh'ini uretir (yakindan uzaga), uzun suredir gorunmeyenleri siler */
static void stream_sections(void) {
    u64 t0 = sceKernelGetSystemTimeWide();
    int built = 0, urgent = 0, oom = 0;
    for (int i = 0; i < nvis; i++) sec[vlist[i]].seen = gt;
    for (int i = 0; i < nvis; i++) {
        Sec *s = &sec[vlist[i]];
        if (!s->dirty) continue;
        int now = full_build || (s->urgent && urgent < 8);
        if (!now && built > 0 && sceKernelGetSystemTimeWide() - t0 > (u64)(s->built ? BUDGET_UPD_US : BUDGET_NEW_US)) continue;
        if (s->urgent) urgent++;
        if (!build_sec(vlist[i])) { oom = 1; break; }
        built++;
    }
    full_build = 0;
    for (int i = 0; i < NSEC; i++) {
        Sec *s = &sec[i];
        if (!s->mem || s->seen == gt) continue; /* bos bolumler bellek tutmaz */
        int sx = i % NCX, sz = (i / NCX) % NCZ, sy = i / (NCX * NCZ);
        int near_ = abs(sx - camsx) <= 1 && abs(sy - camsy) <= 1 && abs(sz - camsz) <= 1;
        if (oom || (!near_ && gt - s->seen > UNLOAD_SEC)) free_sec(s);
    }
}
static void sec_matrix(int si) {
    ScePspFVector3 o = {(float)((si % NCX) * CS), (float)((si / (NCX * NCZ)) * CS), (float)(((si / NCX) % NCZ) * CS)};
    ScePspFVector3 sc = {128.0f, 128.0f, 128.0f}; /* 16 bit kose: 256 birim = 1 blok */
    sceGumLoadIdentity();
    sceGumTranslate(&o);
    sceGumScale(&sc);
}
static void draw_terrain(void) {
    drawnSecs = 0;
#if MC_BACKFACE_CULL
    sceGuEnable(GU_CULL_FACE);
#endif
    for (int i = 0; i < nvis; i++) { /* yakindan uzaga */
        int si = vlist[i];
        Sec *s = &sec[si];
        if (!s->mem) continue;
        drawnSecs++;
        if (!s->grp[8]) continue;
        float x0 = (float)((si % NCX) * CS), z0 = (float)(((si / NCX) % NCZ) * CS), y0 = (float)((si / (NCX * NCZ)) * CS);
        /* kameraya sirti donuk yuz yonleri GE'ye hic gonderilmez */
        float dx = x0 + 8 - cam.ex, dy = y0 + 8 - cam.ey, dz = z0 + 8 - cam.ez;
        int on[8] = { cam.ex > x0, cam.ex < x0 + CS, cam.ey > y0, cam.ey < y0 + CS, cam.ez > z0, cam.ez < z0 + CS, 1,
                      dx * dx + dy * dy + dz * dz < PLANT_DIST * PLANT_DIST }; /* uzaktaki otlar cizilmez */
        sec_matrix(si);
        for (int g = 0; g < 8;) {
            if (!on[g]) { g++; continue; }
            int h = g;
            while (h < 8 && on[h]) h++;
            if (s->grp[h] > s->grp[g]) gx_mesh_draw(&s->gop, s->grp[g], s->grp[h] - s->grp[g]);
            g = h;
        }
    }
    sceGuDisable(GU_CULL_FACE);
    sceGumLoadIdentity();
}
static void draw_water(void) {
    for (int i = nvis - 1; i >= 0; i--) { /* uzaktan yakina */
        Sec *s = &sec[vlist[i]];
        if (!s->mem || !s->ntr) continue;
        sec_matrix(vlist[i]);
        gx_mesh_draw(&s->gtr, 0, s->ntr);
    }
    sceGumLoadIdentity();
}

/* kameranin en yakin kati bloga uzakligi (0 = blogun icinde) */
static float eye_clearance(float ex, float ey, float ez) {
    float best = 4.0f;
    int cx = (int)floorf(ex), cy = (int)floorf(ey), cz = (int)floorf(ez);
    for (int y = cy - 1; y <= cy + 1; y++)
        for (int z = cz - 1; z <= cz + 1; z++)
            for (int x = cx - 1; x <= cx + 1; x++) {
                u8 b = gb(x, y, z);
                if (!solid_b(b)) continue;
                float q[6]; block_box(b, q);
                float dx = fmaxf(0, fmaxf(x + q[0] - ex, ex - x - q[3]));
                float dy = fmaxf(0, fmaxf(y + q[1] - ey, ey - y - q[4]));
                float dz = fmaxf(0, fmaxf(z + q[2] - ez, ez - z - q[5]));
                float d = sqrtf(dx * dx + dy * dy + dz * dz);
                if (d < best) best = d;
            }
    return best;
}

/* ---------------- ana dongu ---------------- */
#define VOID_VIEW 120.0f   /* VOID gorus mesafesi (adalar seyrek oldugu icin ucuz) */
static void frame(float dt, float fps) {
    anim_water(gt);
    /* gokyuzu */
    u8 dc[3] = {135, 206, 235}, nc[3] = {6, 8, 22};
    u8 sk[3];
    for (int i = 0; i < 3; i++) sk[i] = (u8)lerp(nc[i], dc[i], dayf);
    u32 skyc = RGBA(sk[0], sk[1], sk[2], 255);
    if (headW) skyc = RGBA(20, 60, 160, 255);
    if (cur_dim) skyc = cur_dim == 2 ? RGBA(46, 6, 6, 255) : (cur_dim == 3 ? void_sky() : RGBA((int)(30 * boss.light), (int)(9 * boss.light), (int)(5 * boss.light), 255));
    sceGuStart(GU_DIRECT, list);
    sceGuDisable(GU_TEXTURE_2D); setup_tex();
    sceGuDisable(GU_CULL_FACE);
    sceGuDepthMask(GU_FALSE);
    sceGuClearColor(skyc);
    sceGuClearDepth(0);
    sceGuClear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT);
    sceGuDisable(GU_DEPTH_TEST); sceGuDisable(GU_FOG);
    sceGuEnable(GU_BLEND);
    float fovy = 70.0f + fovAdd;
    float fogfar = headW ? 18.0f : rdist * CS - 4.0f, fognear = fogfar * 0.55f;
    if (cur_dim) { /* zifiri karanlik: yalnizca yakin cevre secilir; elde parlaktas isik verir */
        int lamp = inv[hot].id == GLOW;
        fogfar = lamp ? 24.0f : 11.0f; fognear = lamp ? 5.0f : 1.5f;
        if (cur_dim == 2) { fogfar = 44.0f; fognear = 14.0f; } /* Zigher: magma isigi ile daha genis gorus */
        if (cur_dim == 3) fogfar = VOID_VIEW; /* VOID: sis yok, yalnizca gorus mesafesi */
        if (cur_dim == 1 && boss.light > 0) { /* boss savasi: arena aydinlanir */
            fogfar = lerp(fogfar, 56.0f, boss.light); fognear = lerp(fognear, 24.0f, boss.light);
        }
    }
    cam_update(fovy, fogfar);
    if (!headW && !cur_dim) { /* gunes, ay, yildizlar: bakis yonune gore */
        float a = dayT * 2 * PI;
        for (int i = 0; i < 90 && dayf < 0.9f; i++) {
            float th = hf(i, 1, 1) * 2 * PI, el = 0.08f + hf(i, 2, 2) * 1.4f;
            sky_dot(cosf(th) * cosf(el), sinf(el), sinf(th) * cosf(el), 1, RGBA(255, 255, 255, (int)((1 - dayf) * 255)));
        }
        sky_dot(-cosf(a), sinf(a), 0.25f, 15, RGBA(255, 220, 80, 255));
        sky_dot(-cosf(a), sinf(a), 0.25f, 10, RGBA(255, 250, 180, 255));
        sky_dot(cosf(a), -sinf(a), -0.25f, 10, RGBA(225, 230, 240, 255));
    }
    /* VOID: gokyuzunde yildiz yok, karanlik atmosfer */
    flush2d();

    /* 3D */
    sceGuEnable(GU_DEPTH_TEST); sceGuDisable(GU_BLEND);
    sceGuEnable(GU_FOG);
    if (cur_dim == 3) sceGuFog(1000.0f, 2000.0f, skyc); /* VOID: sis hicbir seyi etkilemeyecek kadar uzakta */
    else sceGuFog(fognear, fogfar, skyc);
    sceGumMatrixMode(GU_PROJECTION); sceGumLoadIdentity();
    /* yakin kirpma duzlemi duvara yaklastikca kuculur: kose noktalari bloga giremez (x-ray yok) */
    float clear = eye_clearance(cam.ex, cam.ey, cam.ez);
    float znear = clampf(clear * 0.9f / sqrtf(1 + cam.th * cam.th + cam.tv * cam.tv), 0.05f, 0.3f);
    sceGumPerspective(fovy, 16.0f / 9.0f, znear, 300.0f);
    sceGumMatrixMode(GU_VIEW); sceGumLoadIdentity();
    float shp = 0, shy = 0;
    if (state == ST_PLAY && !cur_dim && cave.on && cave.state == 1 && cave.t > 0.9f) { /* kapi acilirken sarsinti */
        float ddx = pl.x - cave.x, ddz = pl.z - cave.z, amp = 0.014f * clampf(1 - sqrtf(ddx * ddx + ddz * ddz) / 24, 0, 1);
        shp = sinf(gt * 47) * amp; shy = sinf(gt * 39) * amp;
    }
    if (cur_dim == 1 && boss.shake > 0) { shp += sinf(gt * 53) * 0.02f * boss.shake; shy += sinf(gt * 47 + 1) * 0.02f * boss.shake; }
    if (fin.shake > 0) { shp += sinf(gt * 61) * 0.024f * fin.shake; shy += sinf(gt * 53 + 2) * 0.024f * fin.shake; } /* final sarsintisi */
    sceGumRotateX(-pitch - shp); sceGumRotateY(-yaw - shy);
    ScePspFVector3 tr = {-pl.x, -(pl.y + eyeH), -pl.z};
    sceGumTranslate(&tr);
    sceGumMatrixMode(GU_MODEL); sceGumLoadIdentity();

    find_visible();
    stream_sections();

    sceGuEnable(GU_TEXTURE_2D);
    draw_terrain();
    sceGuDisable(GU_TEXTURE_2D);
    if (!headW && !cur_dim) { cam.far = 220.0f; sceGuDisable(GU_FOG); draw_clouds(); sceGuEnable(GU_FOG); cam.far = fogfar; }
    draw_cave();
    draw_fallers();
    draw_mobs();
    draw_boss();
    draw_devil();
    draw_items();
    draw_ptnt();
    draw_particles();
    if (state == ST_PLAY) {
        Ray r = cast(5.0f);
        if (r.hit && !is_hidden(gb(r.x, r.y, r.z))) outline(r.x, r.y, r.z);
        if (mode == 1 && brk_p > 0 && brk_x >= 0 && gb(brk_x, brk_y, brk_z) != AIR) { /* kirilma catlaklari */
            float need = break_time(gb(brk_x, brk_y, brk_z));
            int st = need > 0 ? (int)(brk_p / need * 10) : 0;
            if (st > 9) st = 9;
            sceGuEnable(GU_BLEND); sceGuEnable(GU_TEXTURE_2D);
            box_tile = T_CRACK + st;
            float q[6]; block_box(gb(brk_x, brk_y, brk_z), q);
            box(brk_x + (q[0] + q[3]) * .5f, brk_y + (q[1] + q[4]) * .5f, brk_z + (q[2] + q[5]) * .5f,
                (q[3] - q[0]) * .5f + .005f, (q[4] - q[1]) * .5f + .005f, (q[5] - q[2]) * .5f + .005f, 0, 255, 255, 255);
            box_tile = -1;
            sceGuDisable(GU_TEXTURE_2D);
        }
    }
    sceGuEnable(GU_BLEND); sceGuDepthMask(GU_TRUE);
    sceGuEnable(GU_TEXTURE_2D);
    draw_water();
    sceGuDisable(GU_TEXTURE_2D);
    sceGuDepthMask(GU_FALSE);

    /* 2D */
    sceGuDisable(GU_DEPTH_TEST); sceGuDisable(GU_FOG);
    if (dayf < 0.95f && !cur_dim) rect(0, 0, SCR_W, SCR_H, RGBA(5, 8, 40, (int)((1 - dayf) * 105)));
    if (cur_dim == 1 && boss.light > 0) rect(0, 0, SCR_W, SCR_H, RGBA(120, 40, 10, (int)(26 * boss.light))); /* sicak arena isigi */
    if (fin.glitch > 0 && fin.stage == 1) /* bozulan portal: ekranda parazit seritleri */
        for (int i = 0; i < 6; i++) {
            u32 hv = hsh(i, (int)(gt * 25.0f), 9);
            rect(0, (int)(hv % SCR_H), SCR_W, 1 + (int)((hv >> 8) % 6), (hv & 1) ? RGBA(255, 40, 80, 70) : RGBA(60, 255, 160, 60));
        }
    flush2d();
    if (state == ST_PLAY) draw_hand();
    if (headW) rect(0, 0, SCR_W, SCR_H, RGBA(20, 60, 160, 90));
    if (clear < 0.02f) rect(0, 0, SCR_W, SCR_H, RGBA(8, 6, 4, 246)); /* blok icindeyken icerisi gorunmez */
    if (inv_t > 0.25f) rect(0, 0, SCR_W, SCR_H, RGBA(255, 0, 0, 70));
    if (portal_t > 0) rect(0, 0, SCR_W, SCR_H, RGBA(14, 0, 24, (int)(255 * clampf(portal_t / 1.1f, 0, 1))));
    if (zp_t > 0) rect(0, 0, SCR_W, SCR_H, RGBA(130, 30, 190, (int)(230 * clampf(zp_t / 1.5f, 0, 1))));
    if (fin.flash > 0) rect(0, 0, SCR_W, SCR_H, RGBA(255, 255, 255, (int)(255 * clampf(fin.flash, 0, 1)))); /* patlama parlamasi */
    if (fade_in > 0) rect(0, 0, SCR_W, SCR_H, RGBA(0, 0, 0, (int)(255 * clampf(fade_in, 0, 1))));
    if (state == ST_PLAY || state == ST_DEAD) { draw_hud(fps); draw_boss_hud(); draw_devil_hud(); }
    if (state == ST_MENU) draw_menu();
    else if (state == ST_INV) draw_inv();
    else if (state == ST_CRAFT) draw_craft();
    else if (state == ST_CHEST) draw_chest();
    else if (state == ST_SLEEP) { /* kararip aydinlanan ekran */
        float k = sleepT < 1.5f ? sleepT / 1.5f : 1.0f - (sleepT - 1.5f) / 1.1f;
        rect(0, 0, SCR_W, SCR_H, RGBA(0, 0, 12, (int)(255 * clampf(k, 0, 1))));
        ctext(SCR_W / 2, 126, 3, 0xFFFFFFFF, "UYUYORSUN...");
    }
    else if (state == ST_HELP) draw_help();
    else if (state == ST_DEAD) {
        rect(0, 0, SCR_W, SCR_H, RGBA(120, 0, 0, 160));
        ctext(SCR_W / 2, 100, 4, 0xFFFFFFFF, "OLDUN!");
        ctext(SCR_W / 2, 150, 2, 0xFFFFFFFF, "X: YENIDEN DOGUN");
    }
    flush2d();
    sceGuFinish();
    sceGuSync(0, 0);
    sceDisplayWaitVblankStart();
    sceGuSwapBuffers();
}

static void show_loading(void) {
    sceGuStart(GU_DIRECT, list);
    sceGuDisable(GU_TEXTURE_2D);
    sceGuClearColor(RGBA(20, 20, 30, 255));
    sceGuClear(GU_COLOR_BUFFER_BIT);
    sceGuDisable(GU_DEPTH_TEST); sceGuEnable(GU_BLEND);
    logo(SCR_W / 2, 108, 5, 0xFF55FF55);
    ctext(SCR_W / 2, 160, 2, 0xFFFFFFFF, "DUNYA HAZIRLANIYOR...");
    flush2d();
    sceGuFinish(); sceGuSync(0, 0); sceDisplayWaitVblankStart(); sceGuSwapBuffers();
}

static void menu_action(void) {
    switch (menuSel) {
    case MN_RESUME: state = ST_PLAY; break;
    case MN_MODE: set_mode(!mode); break;
    case MN_TIME: timeMode = (timeMode + 1) % 3; break;
    case MN_AUTOJUMP: autoJump = !autoJump; break;
    case MN_INFO: showInfo = !showInfo; break;
    case MN_SOUND: sndVol = (sndVol + 1) % 6; break;
    case MN_HELP: state = ST_HELP; break;
    case MN_SAVE:
        if (fin.stage == 2) { say("SIMDI KAYDEDILEMEZ!"); state = ST_PLAY; break; } /* dunya cokerken kayit alinmaz */
        say(save_world() ? "DUNYA KAYDEDILDI" : "KAYIT BASARISIZ"); state = ST_PLAY; break;
    case MN_LOAD: show_loading(); say(load_world() ? "DUNYA YUKLENDI" : "KAYIT YUKLENEMEDI"); state = ST_PLAY; break;
    case MN_NEW: show_loading(); new_game((u32)time(NULL)); state = ST_PLAY; say("YENI DUNYA"); break;
    case MN_QUIT: sceKernelExitGame(); break;
    }
}

static void title_frame(void) {
    static const char *TN[4] = {"HAYATTA KALMA", "YARATICI MOD", "KAYITLI DUNYAYI YUKLE", "CIKIS"};
    static const u8 DECO[6] = {GRASS, TOOL(0, 3), TNT, WORKBENCH, TOOL(3, 3), CACTUS};
    sceGuStart(GU_DIRECT, list);
    sceGuDisable(GU_TEXTURE_2D); setup_tex();
    sceGuDisable(GU_CULL_FACE);
    sceGuClearColor(RGBA(120, 185, 235, 255));
    sceGuClearDepth(0);
    sceGuClear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT);
    sceGuDisable(GU_DEPTH_TEST); sceGuDisable(GU_FOG); sceGuEnable(GU_BLEND);
    rect(0, 120, SCR_W, 86, RGBA(170, 215, 245, 255));
    for (int i = 0; i < 15; i++) {
        tspr(i * 32, 206, 32, 32, T_GRASS_S, 0xFFFFFFFF);
        tspr(i * 32, 238, 32, 32, ((i * 7 + 3) % 5 == 0) ? T_COAL : (((i * 5 + 1) % 7 == 0) ? T_IRON : T_DIRT), 0xFFFFFFFF);
    }
    for (int i = 0; i < 4; i++) tspr(22 + i * 142, 174, 32, 32, (i & 1) ? T_ROSE : T_TALLGRASS, 0xFFFFFFFF);
    for (int i = 0; i < 6; i++) {
        int left = i < 3, row = i % 3;
        int y = 22 + row * 52 + (int)(sinf(gt * 2.0f + i) * 4);
        icon(left ? 28 + (row & 1) * 18 : SCR_W - 76 - (row & 1) * 18, y, 48, DECO[i]);
    }
    logo(SCR_W / 2, 32, 5, 0xFF55DDFF);
    ctext(SCR_W / 2, 72, 2, 0xFFFFFFFF, "PSP SURUMU");
    rect(110, 94, 260, 98, RGBA(0, 0, 0, 125));
    for (int i = 0; i < 4; i++) {
        int y = 102 + i * 22;
        if (i == titSel) rect(120, y - 4, 240, 19, RGBA(255, 255, 255, 70));
        ctext(SCR_W / 2, y, 2, i == titSel ? 0xFF55FFFF : 0xFFFFFFFF, TN[i]);
    }
    if (titMsg) ctext(SCR_W / 2, 196, 1, 0xFF3333CC, "KAYIT YUKLENEMEDI");
    ctext(SCR_W / 2, SCR_H - 10, 1, 0xFFFFFFFF, "D-PAD: SEC   A: ONAY");
    flush2d();
    sceGuFinish(); sceGuSync(0, 0); sceDisplayWaitVblankStart(); sceGuSwapBuffers();
}

static void recipe_input(u32 pr, int station) {
    if (pr & PSP_CTRL_UP) recCur = (recCur + nrl - 1) % nrl;
    if (pr & PSP_CTRL_DOWN) recCur = (recCur + 1) % nrl;
    if (pr & PSP_CTRL_CROSS) craft(&REC[rlist[recCur]], station);
    if (pr & PSP_CTRL_CIRCLE) state = ST_PLAY;
}
static void init_palette(void) {
    npal = 0;
    for (int id = 1; id < NB; id++) {
        int hidden = (id > BED && id <= BED_LAST) || (id >= WFLOW && id <= CARROT_LAST) || (id > CHEST && id <= CHEST_LAST) ||
                     (id > DOOR && id <= DOOR_LAST) || id == FRAME || is_hidden(id) || id == ALTAR || id == ZPORTAL;
        if (is_block(id) && !hidden) pal[npal++] = id;
    }
    for (int id = 1; id < NB; id++) if (!is_block(id)) pal[npal++] = id;
}

/* ---------------- Switch girisi: dugmeleri oyunun PSP mantigina esler ---------------- */
static PadState nxPad;
static u64 nxDown;
static u32 map_buttons(u64 k, int st) {
    u32 B = 0;
    if (k & HidNpadButton_Up)    B |= PSP_CTRL_UP;
    if (k & HidNpadButton_Down)  B |= PSP_CTRL_DOWN;
    if (k & HidNpadButton_Left)  B |= PSP_CTRL_LEFT;
    if (k & HidNpadButton_Right) B |= PSP_CTRL_RIGHT;
    if (k & (HidNpadButton_L | HidNpadButton_ZL)) B |= PSP_CTRL_LTRIGGER;
    if (k & (HidNpadButton_R | HidNpadButton_ZR)) B |= PSP_CTRL_RTRIGGER;
    if (k & HidNpadButton_Minus) B |= PSP_CTRL_SELECT;
    if (st == ST_PLAY) {
        if (k & HidNpadButton_A) B |= PSP_CTRL_START;      /* zipla (cift bas: ucus) */
        if (k & HidNpadButton_B) B |= PSP_CTRL_DOWN;       /* comel / ucarken alcal */
        if (k & HidNpadButton_StickL) B |= PSP_CTRL_UP;    /* kosu ac / kapat */
    } else {
        if (k & HidNpadButton_A) B |= PSP_CTRL_CROSS;      /* onay */
        if (k & HidNpadButton_B) B |= PSP_CTRL_CIRCLE;     /* geri */
        if (k & HidNpadButton_X) B |= PSP_CTRL_SQUARE;
        if (k & HidNpadButton_Y) B |= PSP_CTRL_TRIANGLE;
    }
    return B;
}
static float stick_axis(int v) { float f = v / 32767.0f; return f < -1 ? -1 : (f > 1 ? 1 : f); }
static void read_input(SceCtrlData *pad, u32 *pr) {
    padUpdate(&nxPad);
    u64 k = padGetButtons(&nxPad);
    nxDown = padGetButtonsDown(&nxPad);
    HidAnalogStickState l = padGetStickPos(&nxPad, 0), r = padGetStickPos(&nxPad, 1);
    pad->Buttons = map_buttons(k, state);
    *pr = map_buttons(nxDown, state);
    pad->Lx = (unsigned char)(128 + (int)(stick_axis(l.x) * 127.0f));
    pad->Ly = (unsigned char)(128 - (int)(stick_axis(l.y) * 127.0f)); /* yukari = kucuk deger (PSP) */
    pad->Rx = stick_axis(r.x);
    pad->Ry = stick_axis(r.y);
}

int main(void) {
    init_gu();
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    padInitializeDefault(&nxPad);

    gen_tex();
    init_palette();
    init_audio();
    build_recipes(0);
    state = ST_TITLE; mode = 0;

    SceCtrlData pad; memset(&pad, 0, sizeof(pad));
    u64 last = sceKernelGetSystemTimeWide();
    float fpsAcc = 0, fps = 60; int fpsN = 0;
    int selPrev = 0, selCombo = 0; float selHold = 0, lastTap = -9;

    while (appletMainLoop()) {
        u64 now = sceKernelGetSystemTimeWide();
        float dt = (now - last) / 1000000.0f;
        last = now;
        fpsAcc += dt; fpsN++;
        if (fpsAcc >= 0.5f) { fps = fpsN / fpsAcc; fpsAcc = 0; fpsN = 0; }
        if (dt > 0.05f) dt = 0.05f;
        if (dt < 0.001f) dt = 0.001f;
        gt += dt;

        u32 pr;
        read_input(&pad, &pr);
        u32 B = pad.Buttons;
        int selDown = (B & PSP_CTRL_SELECT) != 0;

        /* Switch kisayollari: + menu, Y envanter, X esya at */
        if (nxDown & HidNpadButton_Plus) {
            if (state == ST_PLAY || state == ST_INV || state == ST_CRAFT || state == ST_CHEST) { state = ST_MENU; menuSel = 0; }
            else if (state == ST_MENU || state == ST_HELP) state = ST_PLAY;
        }
        if (nxDown & HidNpadButton_Y) {
            if (state == ST_PLAY) { state = ST_INV; invHeld = -1; invTab = mode == 0 ? 0 : 1; build_recipes(0); recCur = 0; }
            else if (state == ST_INV || state == ST_CRAFT || state == ST_CHEST) state = ST_PLAY;
        }
        if ((nxDown & HidNpadButton_X) && state == ST_PLAY) drop_hand();

        /* SELECT: cift tik = menu, basili + kare = at, basili + ucgen = envanter */
        if (selDown && !selPrev) { selHold = 0; selCombo = 0; }
        if (selDown) {
            selHold += dt;
            if (pr & PSP_CTRL_SQUARE) { if (state == ST_PLAY) drop_hand(); else if (state == ST_INV && invTab == 1) drop_slot(vis_to_slot(invCur)); selCombo = 1; }
            if (pr & PSP_CTRL_TRIANGLE) {
                if (state == ST_PLAY) { state = ST_INV; invHeld = -1; invTab = mode == 0 ? 0 : 1; build_recipes(0); recCur = 0; }
                else if (state == ST_INV || state == ST_CRAFT || state == ST_CHEST) state = ST_PLAY;
                selCombo = 1;
            }
        }
        if (!selDown && selPrev && !selCombo && selHold < 0.35f) {
            if (gt - lastTap < 0.4f) {
                if (state == ST_PLAY || state == ST_INV || state == ST_CRAFT || state == ST_CHEST) { state = ST_MENU; menuSel = 0; }
                else if (state == ST_MENU || state == ST_HELP) state = ST_PLAY;
                lastTap = -9;
            } else lastTap = gt;
        }
        selPrev = selDown;
        if (selDown) pr &= ~(PSP_CTRL_SQUARE | PSP_CTRL_TRIANGLE);

        if (state != ST_PLAY) { useLock = 1; hint = NULL; } /* menuden donunce basili L blok koymasin */
        if (state != ST_PLAY && state != ST_SLEEP &&
            (pr & (PSP_CTRL_UP | PSP_CTRL_DOWN | PSP_CTRL_LEFT | PSP_CTRL_RIGHT | PSP_CTRL_CROSS))) snd(SN_CLICK, 0.5f, 1.0f);
        if (msgT > 0) msgT -= dt;
        if (nameT > 0) nameT -= dt;

        switch (state) {
        case ST_PLAY:
            update_time(dt);
            update_player(dt, &pad, pr);
            update_mobs(dt);
            boss_update(dt);
            update_items(dt);
            update_fire(dt); update_ptnt(dt); update_particles(dt);
            sim_update(dt);
            update_zportal(dt);
            update_cave(dt); /* boyut degistirebildigi icin en sonda */
            finale_update(dt); /* portal cekirdekleri, dunyanin yikilisi, VOID ve Kara Seytan */
            break;
        case ST_TITLE:
            if (pr & PSP_CTRL_UP) titSel = (titSel + 3) % 4;
            if (pr & PSP_CTRL_DOWN) titSel = (titSel + 1) % 4;
            if (pr & PSP_CTRL_CROSS) {
                titMsg = 0;
                if (titSel <= 1) {
                    mode = titSel == 0 ? 1 : 0;
                    show_loading(); new_game((u32)time(NULL)); state = ST_PLAY;
                    say(mode ? "HAYATTA KAL: AGAC KIR!" : "YARATICI MOD");
                } else if (titSel == 2) {
                    show_loading();
                    if (load_world()) { state = ST_PLAY; say("DUNYA YUKLENDI"); } else titMsg = 1;
                } else sceKernelExitGame();
            }
            break;
        case ST_MENU:
            if (pr & PSP_CTRL_UP) menuSel = (menuSel + MN_COUNT - 1) % MN_COUNT;
            if (pr & PSP_CTRL_DOWN) menuSel = (menuSel + 1) % MN_COUNT;
            if (pr & (PSP_CTRL_LEFT | PSP_CTRL_RIGHT)) {
                int d = (pr & PSP_CTRL_RIGHT) ? 1 : -1;
                if (menuSel == MN_MODE) set_mode(!mode);
                else if (menuSel == MN_TIME) timeMode = (timeMode + 3 + d) % 3;
                else if (menuSel == MN_DIST) { rdist += d; if (rdist < 2) rdist = 2; if (rdist > 7) rdist = 7; }
                else if (menuSel == MN_LOOK) { lookSens += d; if (lookSens < 1) lookSens = 1; if (lookSens > 5) lookSens = 5; }
                else if (menuSel == MN_AUTOJUMP) autoJump = !autoJump;
                else if (menuSel == MN_INFO) showInfo = !showInfo;
                else if (menuSel == MN_SOUND) { sndVol += d; if (sndVol < 0) sndVol = 0; if (sndVol > 5) sndVol = 5; }
            }
            if (pr & PSP_CTRL_CROSS) menu_action();
            if (pr & PSP_CTRL_CIRCLE) state = ST_PLAY;
            break;
        case ST_HELP:
            if (pr & (PSP_CTRL_CROSS | PSP_CTRL_CIRCLE | PSP_CTRL_START)) state = ST_MENU;
            break;
        case ST_DEAD:
            if (pr & PSP_CTRL_CROSS) respawn();
            break;
        case ST_INV:
            if (pr & (PSP_CTRL_LTRIGGER | PSP_CTRL_RTRIGGER)) invTab = !invTab;
            if (invTab == 1) {
                int r = invCur / 9, c = invCur % 9;
                if (pr & PSP_CTRL_UP) r = (r + 3) % 4;
                if (pr & PSP_CTRL_DOWN) r = (r + 1) % 4;
                if (pr & PSP_CTRL_LEFT) c = (c + 8) % 9;
                if (pr & PSP_CTRL_RIGHT) c = (c + 1) % 9;
                invCur = r * 9 + c;
                if (pr & PSP_CTRL_CROSS) inv_pick(vis_to_slot(invCur));
                if ((pr & PSP_CTRL_SQUARE) && invHeld < 0) inv_split(vis_to_slot(invCur));
                if (pr & PSP_CTRL_CIRCLE) { if (invHeld >= 0) invHeld = -1; else state = ST_PLAY; }
            } else if (mode == 0) {
                if (pr & PSP_CTRL_LEFT) palCur = (palCur + npal - 1) % npal;
                if (pr & PSP_CTRL_RIGHT) palCur = (palCur + 1) % npal;
                if (pr & PSP_CTRL_UP) palCur = palCur >= PAL_COLS ? palCur - PAL_COLS : palCur;
                if (pr & PSP_CTRL_DOWN) palCur = palCur + PAL_COLS < npal ? palCur + PAL_COLS : npal - 1;
                if (pr & PSP_CTRL_CROSS) { u8 id = pal[palCur]; inv[hot].id = id; inv[hot].n = maxs(id); inv[hot].d = 0; }
                if (pr & PSP_CTRL_SQUARE) { hot = (hot + 1) % 9; }
                if (pr & PSP_CTRL_CIRCLE) state = ST_PLAY;
            } else {
                recipe_input(pr, 0);
            }
            break;
        case ST_CRAFT:
            recipe_input(pr, craftSt);
            break;
        case ST_CHEST: {
            int r = chest_cur / 9, c = chest_cur % 9;
            if (pr & PSP_CTRL_UP) r = (r + 6) % 7;
            if (pr & PSP_CTRL_DOWN) r = (r + 1) % 7;
            if (pr & PSP_CTRL_LEFT) c = (c + 8) % 9;
            if (pr & PSP_CTRL_RIGHT) c = (c + 1) % 9;
            chest_cur = r * 9 + c;
            if (pr & PSP_CTRL_CROSS) chest_move(0);
            if (pr & PSP_CTRL_SQUARE) chest_move(1);
            if (pr & PSP_CTRL_CIRCLE) { state = ST_PLAY; snd(SN_CHEST, 0.6f, 0.8f); }
            break; }
        case ST_SLEEP:
            update_sleep(dt);
            break;
        }
        if (state == ST_TITLE) title_frame(); else frame(dt, fps);
    }
    sceKernelExitGame(); /* Home ile cikis: ses ve grafigi kapatir */
    return 0;
}
