// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BBBB0_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BBBB0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_002BBBB0 func_00187770
typedef struct { int x8; int xC; int x10; int x14; } Sub;
typedef struct { int used; int sock; Sub s; int x18; } SBBBB0;
typedef struct { int x0, x4, x8, xC, x10, x14, x18, x1C, x20, x24; } PBBBB0;
typedef struct { int a; void *b; } LBBBB0;
typedef struct { int gen; int x4; int x8; } E2BB520;
extern SBBBB0 D_0026DDC8[];
extern PBBBB0 D_0026DE00;
extern char D_0026FE80[];
extern int D_002122A4;
extern int sceDbcGetConnection(int);
extern void *memset(void *, int, unsigned int);
extern int sceDbcSendData3(int, int, void *, void *, void *);
extern void sceMc2SifCallback(void);
extern E2BB520 *SyncDma(int);

/* Sends command 4 with the card's geometry; returns the answer's result. */
// src: SYPHON src/lib/func_002BBBB0.c func_002BBBB0
int func_002BBBB0(int i) {
    LBBBB0 l;
    int n;
    if (sceDbcGetConnection(D_0026DDC8[i].sock) == 3) return 0;
    D_0026DE00.x8 = D_0026DDC8[i].s.x8;
    D_0026DE00.xC = D_0026DDC8[i].s.xC;
    D_0026DE00.x10 = D_0026DDC8[i].s.x10;
    D_0026DE00.x14 = D_0026DDC8[i].s.x10 / D_0026DDC8[i].s.xC - 1;
    D_0026DE00.x18 = D_0026DDC8[i].s.x10 / D_0026DDC8[i].s.xC - 2;
    l.a = 0x2080;
    memset(D_0026FE80, 0, 0x100);
    D_002122A4 = 4;
    while (sceDbcSendData3(D_0026DDC8[i].sock, D_002122A4, &l, &D_0026DE00, sceMc2SifCallback) != 1);
    return SyncDma(D_0026DDC8[i].sock)->x8;
}
