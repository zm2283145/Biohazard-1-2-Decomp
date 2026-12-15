// cc: ee-gcc2.9-991111 -Os -G0
/* BOTH GAMES | libraries > sony > libdma > func_0019AA88.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_0019AA88.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0019A4A8 WaitDma
#define func_0019AA88 sceDmaRecv
#include "http/m2c.h"

M2C_UNK func_0019A4A8();


/* extern */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_0019AA88.c func_0019AA88
void func_0019AA88(void *arg0) {
    func_0019A4A8();
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s32 *, 0) = (s32) ((((M2C_FIELD(arg0, s32 *, 0) & ~0xC) | 4) & ~1) | 0x100);
}
