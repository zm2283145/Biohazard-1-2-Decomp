// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc2 > func_002B5000.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B5000.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
extern int D_00211F90;
extern int D_0025BA04;
extern int sceDbcSearchPortSpecific(void *);
extern int _sceMcCoreChangeSocketTypeDbc2Mc(int);
typedef struct { int x0; int x4; int a; int b; char pad[0x20]; } Q2B5000;

// src: SYPHON src/lib/func_002B5000.c sceMc2SearchSocket
int sceMc2SearchSocket(int a, int b) {
    Q2B5000 q;
    int id;
    if (D_00211F90 == 0) return 0x81018001;
    if (D_0025BA04) return 0x81010010;
    q.a = a;
    q.b = b;
    id = sceDbcSearchPortSpecific(&q);
    if (id < 0) return 0x81018002;
    return _sceMcCoreChangeSocketTypeDbc2Mc(id);
}
