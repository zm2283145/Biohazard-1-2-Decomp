// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BBF98_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BBF98.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int a; int h; int b, c, d, e, f; } E2BBF98;
typedef struct { int a, b; } O2BBF98;
typedef struct { int a, b, n; O2BBF98 v; } R2BBF98;
extern E2BBF98 D_0026DDC8[];
extern char D_0026FE80[], D_0026DE00[];
extern int D_002122A4;
extern int sceDbcGetConnection(int);
extern void *memset(void *, int, unsigned int);
extern int sceDbcSendData3(int, int, void *, void *, void *);
extern void sceMc2SifCallback();
extern R2BBF98 *SyncDma(int);

/* Reads the clock (command 10). */
// src: SYPHON src/lib/func_002BBF98.c _sceMcCoreReadClock
int _sceMcCoreReadClock(int idx, O2BBF98 *out) {
    int cmd[4];
    R2BBF98 *r;
    if (sceDbcGetConnection(D_0026DDC8[idx].h) == 3) return 0;
    cmd[0] = 0x2080;
    memset(D_0026FE80, 0, 0x100);
    D_002122A4 = 10;
    while (sceDbcSendData3(D_0026DDC8[idx].h, D_002122A4, cmd, D_0026DE00, sceMc2SifCallback) != 1);
    r = SyncDma(D_0026DDC8[idx].h);
    if (r->n == 0) return 0;
    *out = r->v;
    return r->n;
}
