// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > func_0019A518.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_0019A518.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0019A518 WatchDma
#define func_0019AC40 sceDmaPause
#define func_0019DBD0 scePrintf

typedef struct {
    unsigned int DIR : 1;
    unsigned int p0 : 1;
    unsigned int MOD : 2;
    unsigned int ASP : 2;
    unsigned int TTE : 1;
    unsigned int TIE : 1;
    unsigned int STR : 1;
} tD_CHCR;
typedef union {
    tD_CHCR f;
    unsigned int word;
} uD_CHCR;
typedef struct {
    uD_CHCR chcr;
    unsigned int p0[3];
    unsigned int madr;
    unsigned int p1[3];
    unsigned int qwc;
    unsigned int p2[3];
    unsigned int tadr;
    unsigned int p3[3];
    unsigned int as0;
    unsigned int p4[3];
    unsigned int as1;
    unsigned int p5[11];
    unsigned int sadr;
} sceDmaChan;
extern void func_0019DBD0(const char *format, ...);
extern unsigned int func_0019AC40(sceDmaChan *d);


extern char D_00219378[];
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_0019A518.c func_0019A518
void func_0019A518(sceDmaChan *d, unsigned int addr, int limit) {
    int n = (limit) ? (limit) : (0x1000000);
    while ((*((volatile unsigned int *)(&d->madr))) < addr) {
        if ((--n) < 0) {
            func_0019DBD0(D_00219378 /* "libdma: sync timeout\n" */);
            func_0019AC40(d);
        }
    }
}
