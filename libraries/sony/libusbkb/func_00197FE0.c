// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libusbkb > func_00197FE0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_00197FE0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_011FEDC0 USBKB
#define func_00197FE0 sceUsbKbSetCodeType
#include "http/m2c.h"

extern char D_011FEDC0[];


// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_00197FE0.c func_00197FE0
s32 func_00197FE0(s32 arg0, u32 arg1) {
    if (arg0 >= M2C_FIELD(((void *)D_011FEDC0), s32 *, 0)) {
        return -0xB;
    }
    if (arg1 >= 2U) {
        return -0xC;
    }
    M2C_FIELD(((arg0 * 0x38) + M2C_FIELD(((void *)D_011FEDC0), s32 *, 4)), u32 *, 4) = arg1;
    return 0;
}
