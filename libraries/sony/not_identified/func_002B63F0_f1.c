// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B63F0_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B63F0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

/* Returns whether a path has no '?', no '*' and no control characters. */
// src: SYPHON src/lib/func_002B63F0.c isCorrFname
int isCorrFname(char* s) {
    for (; *s != 0; s++) {
        if (*s == '?' || *s == '*' || *s < 0x20) return 0;
    }
    return 1;
}
