// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libnetcnfif > copy in netwk > my_read.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BCA38.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "libgcc/types_7.h"
extern int D_006B9660;
extern int sceMc2ReadFile(int h, int a, int b, int c, int d);


/* Forwards to sceMc2ReadFile using the global handle D_006B9660. */
// src: SYPHON src/lib/func_002BCA38.c my_read
int my_read(int unused0, int unused1, int a, int b, int c, int d) {
    return sceMc2ReadFile(D_006B9660, a, b, c, d);
}
