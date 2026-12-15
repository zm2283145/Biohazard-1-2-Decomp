// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > atof.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgcc/libgcc_5.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "libgcc/types_7.h"

extern int strtod(int, int);

// src: SYPHON src/lib/libgcc/libgcc_5.c atof
int atof(int a0)  {
    return strtod(a0, 0);
}

extern long strtol(const char* s, char** end, int base);

/* atoi: strtol(s, NULL, 10). */
// src: SYPHON src/lib/libgcc/libgcc_5.c atoi
int atoi(const char* s)  {
    return (int)strtol(s, 0, 10);
}
