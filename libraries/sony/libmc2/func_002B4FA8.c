// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc2 > func_002B4FA8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B4FA8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
extern int D_00211F90;
extern int D_0025BA04;
extern int _sceMcCoreDeleteSocket(int);

// src: SYPHON src/lib/func_002B4FA8.c sceMc2DeleteSocket
int sceMc2DeleteSocket(int a) {
    if (D_00211F90 == 0) return 0x81018001;
    if (D_0025BA04) return 0x81010010;
    return _sceMcCoreDeleteSocket(a) ? 0 : 0x81018002;
}
