// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BB738_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB738.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
extern int D_0026DDC0[];
extern void DeleteSema(int);

/* Deletes the core layer's two semaphores. */
// src: SYPHON src/lib/func_002BB738.c _sceMcCoreEnd
int _sceMcCoreEnd(void) {
    if (D_0026DDC0[0] >= 0) DeleteSema(D_0026DDC0[0]);
    if (D_0026DDC0[1] >= 0) DeleteSema(D_0026DDC0[1]);
    return 1;
}
