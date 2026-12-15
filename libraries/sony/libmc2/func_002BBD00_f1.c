// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BBD00_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BBD00.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int x0, x4, x8, xC, x10, x14, x18; } E2BBD00;
extern E2BBD00 D_0026DDC8[];
extern char D_0026FE80[];
extern char D_0026DE00[];
extern int D_002122A4;
extern int sceDbcGetConnection(int);
extern void *memset(void *, int, unsigned int);
extern void SyncDCache(char *, char *);
extern int sceDbcSendData3(int, int, int *, char *, void (*)(void));
extern void sceMc2SifCallback(void);
extern char *SyncDma(int);

/* Asks whether a new card is in the port (command 0xC). */
// src: SYPHON src/lib/func_002BBD00.c _sceMcCoreCheckNewCard
int _sceMcCoreCheckNewCard(int i) {
    int hdr[4];
    if (sceDbcGetConnection(D_0026DDC8[i].x4) == 3) return 0;
    hdr[0] = 0x2080;
    memset(D_0026FE80, 0, 0x100);
    SyncDCache(D_0026FE80, D_0026FE80 + 0xFF);
    D_002122A4 = 0xC;
    while (sceDbcSendData3(D_0026DDC8[i].x4, D_002122A4, hdr, D_0026DE00, sceMc2SifCallback) != 1)
        ;
    return *(int *)(SyncDma(D_0026DDC8[i].x4) + 8) != 0;
}
