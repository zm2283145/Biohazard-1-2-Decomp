// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > findfp_0__cleanup_r.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/findfp.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "libc/newlib_stdio.h"
#include "cri/string_2.h"
#include "libc/newlib_mallocr.h"

// src: DW4 src/newlib/findfp.c _cleanup_r
void _cleanup_r(struct _reent *ptr)  {
    _fwalk(ptr, fflush);
}
