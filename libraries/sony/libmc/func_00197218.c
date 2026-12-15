// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc > func_00197218.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libmc/func_00197218.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define D_005CAA58 gRomName
#define func_001971A8 GetRomName
#define func_00197218 IsT10K
#include "http/m2c.h"

M2C_UNK func_001971A8();
extern char D_005CAA58[];

// src: PES6 src/overlays/ntgui2eu/sdk/libmc/func_00197218.c func_00197218
s32 func_00197218(void) {
    if (M2C_FIELD(((void *)D_005CAA58), s8 *, 0) == 0) {
        func_001971A8();
    }
    return M2C_FIELD(((void *)D_005CAA58), s8 *, 4) == 0x54;
}
