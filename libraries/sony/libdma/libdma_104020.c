// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libdma > libdma_104020.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgraph/libgraph_104020.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_004E1DB8 sceDmaCurrentEnv

typedef struct { int w[5]; } S4020;
extern S4020 D_004E1DB8;

// src: SYPHON src/lib/libgraph/libgraph_104020.c sceDmaGetEnv
S4020* sceDmaGetEnv(S4020* d) {
    *d = D_004E1DB8;
    return d;
}

#include "libgcc/types_7.h"


// src: SYPHON src/lib/libgraph/libgraph_104020.c sceDmaPutStallAddr
int sceDmaPutStallAddr(int a0) {
    int tmp0;

    tmp0 = *(int*)(char*)268492896;
    *(int*)((char*)268492896) = a0;
    return tmp0;
}

