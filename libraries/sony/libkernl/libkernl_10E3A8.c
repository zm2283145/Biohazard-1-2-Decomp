// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > libkernl_10E3A8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libkernl/libkernl_10E3A8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "libgcc/types_7.h"
#if 0 /* merge_units */
#endif /* merge_units */
#undef Deci2Call /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef Deci2Call /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef Deci2Call /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef Deci2Call /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef Deci2Call /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef Deci2Call /* merge_units */

typedef struct { int size; int count; unsigned char* rd; unsigned char* wr; unsigned char buf[1]; } Ring_0010E4E8;

extern Ring_0010E4E8 D_0023CF80;

// src: SYPHON src/lib/libkernl/libkernl_10E3A8.c QueueInit
Ring_0010E4E8* QueueInit(int size)  {
    Ring_0010E4E8* r = &D_0023CF80;
    r->count = 0;
    r->wr = r->buf;
    r->rd = r->buf;
    r->size = size;
    return r;
}
