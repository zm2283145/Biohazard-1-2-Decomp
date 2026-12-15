// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libgraph > libgraph_103228_0_sceGsSwapDBuff.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgraph/libgraph_103228.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

int sceGsPutDrawEnv(unsigned long *tag);

#if 0 /* merge_units */
#endif /* merge_units */
#undef sceGsSetDefClear /* merge_units */

extern void sceGsPutDispEnv(void *);

#if 0 /* merge_units */

extern int sceGsPutDrawEnv(void *);

#endif /* merge_units */
#define sceGsPutDrawEnv(a0) (sceGsPutDrawEnv((unsigned long *)(a0))) /* merge_units */

// src: SYPHON src/lib/libgraph/libgraph_103228.c sceGsSwapDBuff
int sceGsSwapDBuff(char *db, int field)  {
    int odd = field & 1;
    int r;
    sceGsPutDispEnv(db + odd * 0x28);
    if (odd) r = sceGsPutDrawEnv(db + 0x140);
    else r = sceGsPutDrawEnv(db + 0x50);
    return r;
}

#undef sceGsPutDrawEnv /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef sceGsGetGParam /* merge_units */
