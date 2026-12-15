// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > strtod.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/strtod.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "libc/newlib_mprec.h"

double _strtod_r(struct _reent *, const char *, char **);

double strtod(const char *s00, char **se);

double
_strtod_r(struct _reent *ptr ,
        const char *s00 ,
        char **se);

// src: DW4 src/newlib/strtod.c strtod
double strtod(const char *s00, char **se)  {
    return _strtod_r(_REENT, s00, se);
}

// src: DW4 src/newlib/strtod.c strtodf
float strtodf(const char *s00, char **se)
{
  return strtod (s00, se);
}
