// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libusbkb > func_00199430.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/copy_scratchpad_render_vectors.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00198E70 sceVu0OuterProduct
#define func_00198EB8 sceVu0Normalize
#define func_00198F40 sceVu0InversMatrix
#define func_00199078 sceVu0TransMatrix
#define func_00199120 sceVu0UnitMatrix
#define copy_scratchpad_render_vectors sceVu0CameraMatrix
#include "http/types_5.h"

extern s32 func_00199120(void *);
extern void func_00198E70(s32, s32, s32);
extern void func_00198EB8(s32, s32);
extern void func_00199078(void *, void *, s32);
extern void func_00198F40(void *, void *);


// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/copy_scratchpad_render_vectors.c copy_scratchpad_render_vectors
void copy_scratchpad_render_vectors(int arg0, int arg1, int arg2, int arg3) {
    u8 buffer[16];
    u8 buffer2[16];
    u8 buffer3[32];
    u8 buffer4[16];

    func_00199120(buffer);
    func_00198E70((int)buffer4, arg3, arg2);
    func_00198EB8((int)buffer, (int)buffer4);
    func_00198EB8((int)buffer3, arg2);
    func_00198E70((int)buffer2, (int)buffer3, (int)buffer);
    func_00199078(buffer, buffer, arg1);
    func_00198F40((void *)arg0, buffer);
}
