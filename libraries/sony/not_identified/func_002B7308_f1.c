// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B7308_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B7308.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { char pad[0x28]; unsigned short f28; short p; unsigned short f2C; short p2; int f30; } A;
typedef struct { int a, b, c, d; } M;
extern int store_four_word_libmc2_device_geometry_descriptor(int, M *);

/* Gives the core layer the card's page size, pages per block and page count from the superblock. */
// src: SYPHON src/lib/func_002B7308.c _reset_problem_patch
int _reset_problem_patch(int x, A *a) {
    M m;
    m.a = a->f28;
    m.b = a->f2C;
    m.c = (a->f30 << 10) / a->f28;
    m.d = 1;
    return store_four_word_libmc2_device_geometry_descriptor(x, &m);
}
