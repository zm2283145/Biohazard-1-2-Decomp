// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B7308_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B7308.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define _reset_problem_patch func_00183180
#define func_002BB970 func_00187860
typedef struct { char pad[0x28]; unsigned short f28; short p; unsigned short f2C; short p2; int f30; } A;
typedef struct { int a, b, c, d; } M;
extern int func_002BB970(int, M *);

/* Gives the core layer the card's page size, pages per block and page count from the superblock. */
// src: SYPHON src/lib/func_002B7308.c _reset_problem_patch
int _reset_problem_patch(int x, A *a) {
    M m;
    m.a = a->f28;
    m.b = a->f2C;
    m.c = (a->f30 << 10) / a->f28;
    m.d = 1;
    return func_002BB970(x, &m);
}
