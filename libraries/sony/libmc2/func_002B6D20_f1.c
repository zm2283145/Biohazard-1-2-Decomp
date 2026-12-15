// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002B6D20_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6D20.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

extern int _sceMcFatReadFatData(int idx, int n, int *err);

/* Returns a cluster's FAT entry: the link to the next cluster. A free cluster (0x7FFFFFFF) is an error here. */
// src: SYPHON src/lib/func_002B6D20.c _sceMcFatGetNextClust
int _sceMcFatGetNextClust(int idx, int cl, int *err) {
    int next = _sceMcFatReadFatData(idx, cl, err);
    if (next == 0x7FFFFFFF) {
        *err = 0x81019002;
    }
    return next;
}
