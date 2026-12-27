// cc: ee-gcc2.9-991111-01 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libkernl > libkernl_1158F8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libkernl/libkernl_1158F8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define D_00486598 _kTLBRefillHandler

int SetVTLBRefillHandler(int, int *);

extern unsigned int D_00486598[2];

extern int func_0011D040;

unsigned int _kTLBRefillHandler[2] = { 0 };

// src: SYPHON src/lib/libkernl/libkernl_1158F8.c SetTLBHandler
int SetTLBHandler(int arg0)  {
    (*(int*)D_00486598) = arg0;
    SetVTLBRefillHandler(1, &func_0011D040);
    SetVTLBRefillHandler(2, &func_0011D040);
    SetVTLBRefillHandler(3, &func_0011D040);
    return arg0;
}

#if 0 /* merge_units */

extern int SetVTLBRefillHandler(int, void *);

#endif /* merge_units */
#define SetVTLBRefillHandler(a0, a1) (SetVTLBRefillHandler((a0), (int *)(a1))) /* merge_units */
#undef SetVTLBRefillHandler /* merge_units */
