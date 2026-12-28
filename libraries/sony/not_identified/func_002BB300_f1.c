// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > sony > not identified > func_002BB300_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00186EC0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

extern const int dat_0048BE60[][0x61]; /* the bad block list, one superblock (0x184 bytes) after the other */

const int dat_0048BE60[1][0x61] = {
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
};

/* Returns whether a block is in the card's bad block list (superblock offset 0xD0). */
// src: SYPHON src/lib/func_00186EC0.c func_00186EC0
int func_00186EC0(int i, int blk) {
    const int *bad = dat_0048BE60[i];
    int k;
    for (k = 0; k < 32; k++) {
        if (bad[k] == blk) {
            return 1;
        }
    }
    return 0;
}
