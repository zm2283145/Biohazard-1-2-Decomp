// cc: ee-gcc2.9-991111-01 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libgraph > libgraph_103D08.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgraph/libgraph_103D08.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define D_00485EE0 dch

const unsigned int dch[10] = {
    0x10008000, 0x10009000, 0x1000A000, 0x1000B000, 0x1000B400, 0x1000C000, 0x1000C400, 0x1000C800, 0x1000D000,
    0x1000D400,
};

// src: SYPHON src/lib/libgraph/libgraph_103D08.c memclr
void memclr(signed char *arg0, int arg1)  {
    int var_v0;
    signed char *var_a0;

    var_a0 = arg0;
    var_v0 = arg1 - 1;
    if (arg1 != 0) {
        do {
            *var_a0 = 0;
            var_v0 -= 1;
            var_a0 += 1;
        } while (var_v0 != -1);
    }
}

#include "libgcc/types_7.h"

extern const unsigned int D_00485EE0[10];

// src: SYPHON src/lib/libgraph/libgraph_103D08.c sceDmaGetChan
int sceDmaGetChan(unsigned int arg0)  {
    if (arg0 < 10) {
        return ((int*)D_00485EE0)[arg0];
    }
    return 0;
}
