// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -g
/* BOTH GAMES | libraries > cri > not identified > func_0016C228.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/middleware/cri/cri_cvfs/func_0016C228.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define func_0016A550 cvFsError
#define func_0016A8B0 getDevice
#define func_0016C228 cvFsSetDefVol
#include "http/types_5.h"

void func_001C48E8__as_memset(s32 *, s32, s32) __asm__("memset");

extern u8 D_0021DFE0[], D_0021E008[], D_0021E030[];

extern void func_0016A550(u8 *);

extern u8 *func_0016A8B0(s32);

extern void func_001C48E8__as_memset(s32 *, s32, s32);

// src: PES6 src/middleware/cri/cri_cvfs/func_0016C228.c func_0016C228
void func_0016C228(s32 a, s32 b)  {
    s32 buf[5];
    u8 *o;
    if (a == 0) {
        func_0016A550(D_0021DFE0);
        return;
    }
    if (b == 0) {
        func_0016A550(D_0021E008);
        return;
    }
    o = func_0016A8B0(a);
    if (o == 0) {
        func_0016A550(D_0021E030);
        return;
    }
    func_001C48E8__as_memset(buf, 0, 20);
    buf[1] = b;
    if (*(void **)(o + 0x60) != 0)
        ((void (*)(s32 *, s32, s32, s32)) * (void **)(o + 0x60))(buf, 6, 0, 0);
}
