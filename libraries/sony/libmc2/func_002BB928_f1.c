// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BB928_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB928.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int used; int id; char pad[0x14]; } SBB928;
extern SBB928 D_0026DDC8[];

/* Returns the entry of a socket, or -1. */
// src: SYPHON src/lib/func_002BB928.c _sceMcCoreChangeSocketTypeDbc2Mc
int _sceMcCoreChangeSocketTypeDbc2Mc(int id) {
    int i;
    for (i = 0; i < 2; i++)
        if (D_0026DDC8[i].used && D_0026DDC8[i].id == id) return i;
    return -1;
}
