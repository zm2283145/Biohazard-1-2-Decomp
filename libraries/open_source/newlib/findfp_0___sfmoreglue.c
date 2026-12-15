// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > findfp_0___sfmoreglue.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/findfp.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "libc/newlib_stdio.h"
#include "cri/string_2.h"
#include "libc/newlib_mallocr.h"

// src: DW4 src/newlib/findfp.c __sfmoreglue
struct _glue *__sfmoreglue(struct _reent *d, int n)  {
    struct _glue *g;
    FILE *p;

    g = _malloc_r(d, sizeof(*g) + n * sizeof(FILE));
    if (g == 0) {
        return 0;
    }
    p = (FILE *)(g + 1);
    g->_next = 0;
    g->_niobs = n;
    g->_iobs = p;
    memset(p, 0, n * sizeof(FILE));
    return g;
}
