// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > libkernl_116508.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libkernl/libkernl_116508.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

extern void GetOsdConfigParam(unsigned int *);

extern void SetOsdConfigParam(unsigned int *);

// src: SYPHON src/lib/libkernl/libkernl_116508.c PatchIsNeeded
int PatchIsNeeded(void)  {
    unsigned int cfg[2];
    GetOsdConfigParam(&cfg[0]);
    cfg[1] = (cfg[0] & ~0xE000) | 0x2000;
    SetOsdConfigParam(&cfg[1]);
    GetOsdConfigParam(&cfg[1]);
    SetOsdConfigParam(&cfg[0]);
    return ((cfg[1] >> 13) & 7) == 0;
}

typedef struct { int a; int b; } Pair6570;

extern const unsigned int dat_004868D8[490];

extern void * const dat_00487080[6];

extern int PatchIsNeeded(void);

extern void setup_void_3(int, int);

extern int GetEntryAddress_void_2(int);

extern void Copy_void_3(unsigned int, void *, int);

extern void FlushCache(int);

// src: SYPHON src/lib/libkernl/libkernl_116508.c InitExecPS2
void InitExecPS2(void)  {
    Pair6570 *p;
    unsigned int i;
    if (PatchIsNeeded()) {
        setup_void_3(((Pair6570*)dat_00487080)[0].a, ((Pair6570*)dat_00487080)[0].b);
        Copy_void_3(0x80074000, ((char*)dat_004868D8), 0x7A8);
        FlushCache(0);
        FlushCache(2);
        setup_void_3(((Pair6570*)dat_00487080)[1].a, ((Pair6570*)dat_00487080)[1].b);
        p = &((Pair6570*)dat_00487080)[2];
        for (i = 2; i < 3; i++, p++) {
            setup_void_3(p->a, GetEntryAddress_void_2(p->a));
        }
    }
}
