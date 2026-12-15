// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libmc > func_001974E0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libmc/func_001974E0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_001974E0 tobcd
#include "http/m2c.h"


// src: PES6 src/overlays/ntgui2eu/sdk/libmc/func_001974E0.c func_001974E0
s32 func_001974E0(s32 arg0) {
    u32 temp_a0;

    temp_a0 = arg0 & 0xFF;
    return (((temp_a0 / 10U) * 6) + temp_a0) & 0xFF;
}

// src: SYPHON src/lib/func_003263E8.c frombcd
unsigned char frombcd(unsigned char x)
{
    unsigned char t = (x >> 4) * 6;
    return x - t;
}
