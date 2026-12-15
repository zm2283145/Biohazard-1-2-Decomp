// cc: ee-gcc2.9-991111 -Os -G0
/* BOTH GAMES | libraries > sony > libdma > func_0019AB50.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_0019AB50.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0019A4A8 WaitDma
#define func_0019A5A0 CheckAddress
#define func_0019AB50 sceDmaRecvI
#include "http/m2c.h"

extern u32 func_0019A5A0(u32);
M2C_UNK func_0019A4A8(void *);


/* extern */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_0019AB50.c func_0019AB50
void func_0019AB50(void *arg0, u32 arg1, s32 arg2) {
    u32 temp_s1;

    temp_s1 = func_0019A5A0(arg1);
    func_0019A4A8(arg0);
    if (M2C_FIELD(arg0, u32 *, 0x10) != 0xFFFFFFFF) {
        M2C_FIELD(arg0, u32 *, 0x10) = temp_s1;
    }
    M2C_FIELD(arg0, s32 *, 0x20) = arg2;
    M2C_FIELD(arg0, s32 *, 0) = (s32) ((((M2C_FIELD(arg0, s32 *, 0) & ~0xC) | 8) & ~1) | 0x100);
}
