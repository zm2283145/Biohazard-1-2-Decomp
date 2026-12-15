// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libgraph > libgraph_103228_0_sceGsSyncV.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgraph/libgraph_103228.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

typedef struct { short sceGsInterMode; short sceGsOutMode; short sceGsFFMode; short sceGsVersion; } sceGsGParam;

extern sceGsGParam *sceGsGetGParam(void);

#if 0 /* merge_units */
#endif /* merge_units */
#undef sceGsSetDefClear /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef sceGsPutDrawEnv /* merge_units */

typedef struct { short x0; short x2; int x4; int x8; } GsInfo3710;

#if 0 /* merge_units */

extern GsInfo3710 *sceGsGetGParam(void);

#endif /* merge_units */
#define sceGsGetGParam() ((GsInfo3710 *)sceGsGetGParam()) /* merge_units */

extern void VSync(void);

extern long VSync2(void);

// src: SYPHON src/lib/libgraph/libgraph_103228.c sceGsSyncV
int sceGsSyncV(void)  {
    GsInfo3710 *g = sceGsGetGParam();
    long v;
    if (g->x8 == 0) {
        VSync();
        if (g->x0 != 1) return 1;
        return (int)((*(volatile unsigned long *)0x12001000 >> 13) & 1);
    }
    v = (VSync2() >> 13) & 1;
    if (g->x0 != 1) return 1;
    return (int)v;
}

#undef sceGsGetGParam /* merge_units */
