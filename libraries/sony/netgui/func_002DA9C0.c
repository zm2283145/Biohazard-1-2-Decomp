// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > netgui > func_002DA9C0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DA9C0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_003B31FC ginit
#define func_002DA938 sceNetcnfifFreeWorkarea
#define func_002DA9C0 sceNetcnfifTerm
#define func_002DB0B8 sce_sync
#include "http/m2c.h"

extern s32 D_003B31FC;
s32 func_002DA938(void);
void func_002DB0B8(s32);


// src: PES6 src/sdk/netcnfif/func_002DA9C0.c func_002DA9C0
s32 func_002DA9C0(void) {
    s32 r = func_002DA938();

    func_002DB0B8(0);
    D_003B31FC = 0;
    return r;
}
