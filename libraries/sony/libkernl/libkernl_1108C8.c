// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > libkernl_1108C8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libkernl/libkernl_1108C8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define D_00486248 _fs_iob_semid
#define D_0048624C _fs_fsq_semid
#if 0 /* merge_units */
#endif /* merge_units */
#undef D_004E4780 /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef sceSifGetNextRequest /* merge_units */
#undef sceSifExecRequest /* merge_units */

typedef struct { int currentCount; int maxCount; int initCount; int numWaitThreads; unsigned int attr; unsigned int option; } SemaParam0C50;

extern int CreateSema(SemaParam0C50 *);

extern int D_00486248;

extern int D_0048624C;

// src: SYPHON src/lib/libkernl/libkernl_1108C8.c _sceFsIobSemaMK
void _sceFsIobSemaMK(void)  {
    SemaParam0C50 p;
    if (D_00486248 == -1) {
        p.option = 0;
        p.initCount = 1;
        p.maxCount = 1;
        D_00486248 = CreateSema(&p);
        D_0048624C = CreateSema(&p);
    }
}

extern int D_00486248;

extern void _sceFsIobSemaMK(void);

#if 0 /* merge_units */
#endif /* merge_units */
#undef D_004E5D00 /* merge_units */
