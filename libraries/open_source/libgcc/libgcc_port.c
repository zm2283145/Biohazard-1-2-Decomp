// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > libgcc > libgcc_port.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/libgcc/libgcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define func_0011B970 __fixunsdfdi
#define func_0011BA88 __fixdfdi

__asm__(".set nomove");

typedef long DItype;

typedef unsigned long UDItype;

typedef double DFtype;

extern UDItype func_0011B970(DFtype a);

// src: SYPHON src/lib/libgcc/libgcc.c func_0011BA88
DItype func_0011BA88(DFtype a)  {
  if (a < 0)
    return - func_0011B970 (-a);
  return func_0011B970 (a);
}

__asm__(".set nomove");

#include "libgcc/types_7.h"
#if 0 /* merge_units */
#endif /* merge_units */
#undef SoftFloat_PackFloat /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef SoftFloat_UnpackFloat /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef SoftFloat_UnpackDouble /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef SoftFloat_UnpackDouble /* merge_units */
