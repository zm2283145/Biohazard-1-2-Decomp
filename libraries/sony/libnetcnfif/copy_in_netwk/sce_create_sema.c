// cc: ee-gcc2.9-991111-01 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libnetcnfif > copy in netwk > sce_create_sema.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027D2F8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_0048B378 g_sema_callrpc
typedef struct { int currentCount; int maxCount; int initCount; int numWaitThreads; unsigned int attr; unsigned int option; } SemaParamD2F8;
extern int CreateSema(SemaParamD2F8 *);
extern unsigned int D_0048B378[2];

unsigned int g_sema_callrpc[2] = {
    0xFFFFFFFF, 0,
};

// src: SYPHON src/lib/func_0027D2F8.c sce_create_sema
int sce_create_sema(void) {
    SemaParamD2F8 p;
    if ((*(volatile int*)D_0048B378) >= 0) return -1;
    p.initCount = 0;
    p.maxCount = 1;
    (*(volatile int*)D_0048B378) = CreateSema(&p);
    if ((*(volatile int*)D_0048B378) < 0) return -1;
    return (*(volatile int*)D_0048B378);
}
