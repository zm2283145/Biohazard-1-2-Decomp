// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libusbkb > func_001995A0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_001995A0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_001990A8 sceVu0CopyVector
#define func_001995A0 sceVu0LightColorMatrix
#include "http/m2c.h"

extern void func_001990A8(void *, void *);

// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_001995A0.c func_001995A0
void func_001995A0(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4) {
    func_001990A8(arg0, arg1);
    func_001990A8(arg0 + 0x10, arg2);
    func_001990A8(arg0 + 0x20, arg3);
    func_001990A8(arg0 + 0x30, arg4);
}
