// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BC0C8_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BC0C8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

typedef struct { int x8; int xC; int x10; int x14; } Sub;

typedef struct { int used; int sock; Sub s; int x18; } SBBBB0;

typedef struct { int x0, x4, x8, xC, x10, x14, x18, x1C, x20, x24; } PBBBB0;

typedef struct { int gen; int x4; int x8; } E2BB520;

extern SBBBB0 D_0026DDC8[];

extern PBBBB0 D_0026DE00;

extern char D_0026FE80[];

extern int D_002122A4;

extern int sceDbcGetConnection(int);

extern void *memset(void *, int, unsigned int);

extern int sceDbcSendData3(int, int, void *, void *, void *);

extern void sceMc2SifCallback(void);

extern void *memcpy(void *, const void *, unsigned int);

extern char D_0026FF00[];

extern int scePrintf(const char *, ...);

extern E2BB520 *SyncDmaForRead(int);


extern void SyncDCache(void *, void *);

char D_002234B8[16] = "SendDataHoge\n";

/* Reads n pages from sec on into buf (command 1); returns n, or 0 when it fails. */
// src: SYPHON src/lib/func_002BC0C8.c _sceMcCoreReadPage2
int _sceMcCoreReadPage2(int i, char *buf, int sec, int n, int x)  {
    struct { int a; char *b; } l;
    char *src;
    int k;
    l.b = buf;
    if (sceDbcGetConnection(D_0026DDC8[i].sock) == 3) return 0;
    D_0026DE00.x0 = sec;
    D_0026DE00.x4 = n;
    D_0026DE00.x8 = D_0026DDC8[i].s.x8;
    D_0026DE00.xC = D_0026DDC8[i].s.xC;
    D_0026DE00.x10 = D_0026DDC8[i].s.x10;
    D_0026DE00.x14 = D_0026DDC8[i].s.x10 / D_0026DDC8[i].s.xC - 1;
    D_0026DE00.x18 = D_0026DDC8[i].s.x10 / D_0026DDC8[i].s.xC - 2;
    D_0026DE00.x1C = 0;
    D_0026DE00.x20 = 0;
    D_0026DE00.x24 = x;
    l.a = 0x2080;
    memset(D_0026FE80, 0, 0x100);
    D_002122A4 = 1;
    while (sceDbcSendData3(D_0026DDC8[i].sock, D_002122A4, &l, &D_0026DE00, sceMc2SifCallback) != 1)
        scePrintf(D_002234B8 /* "SendDataHoge\n" */);
    if (SyncDmaForRead(D_0026DDC8[i].sock)->x8 == 0) return 0;
    src = D_0026FF00;
    buf = l.b;
    for (k = 0; k < n; k++) {
        SyncDCache(src, src + D_0026DE00.x8);
        memcpy(buf, src, D_0026DE00.x8);
        src += D_0026DE00.x8;
        buf += D_0026DE00.x8;
    }
    return n;
}
