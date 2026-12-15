// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BA9E8_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BA9E8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

typedef struct { int a; int b; int s; int c; char d[0x2000]; } R;
extern R D_00269580[];

/* Marks both cards' write caches as empty. */
// src: SYPHON src/lib/func_002BA9E8.c _sceMcpInit
int _sceMcpInit(void) {
    int i;
    for (i = 0; i < 2; i++) {
        D_00269580[i].a = -1;
        D_00269580[i].c = 0;
    }
    return 1;
}
