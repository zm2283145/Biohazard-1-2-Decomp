// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libnetcnfif > copy in netwk > sce_cbfunc.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027D2D0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code. Everything else of
   the file is a declaration here. */
extern void iSignalSema(void);

// src: SYPHON src/lib/func_0027D2D0.c sce_cbfunc
void sce_cbfunc(void) {
    iSignalSema();
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
}
