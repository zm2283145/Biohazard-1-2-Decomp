// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BC2A8_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00187E68.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int v; int pad[6]; } EC2A8;
extern EC2A8 D_0026DDDC[];
extern void _sceMcCoreReadPage2(int i, int a, int b, int c, int v);

/* Reads pages, with the last of the card's four geometry words as _sceMcCoreReadPage2's fifth argument. */
// src: SYPHON src/lib/func_00187E68.c func_00187E68
void func_00187E68(int i, int a, int b, int c) {
    _sceMcCoreReadPage2(i, a, b, c, D_0026DDDC[i].v);
}
