// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BC1128.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_DIAG_check_stack: keeps the lowest stack address seen, with the source file, line and hit count that reached it.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC1128.c. */

#include "http/types_5.h"

extern u32 D_007186B0;

extern s32 D_00720728;

extern s32 D_0072072C;

extern s32 D_00720730;

// src: PES6 src/overlays/https/func_00BC1128.c func_00BC1128
s32 R_DIAG_check_stack(u32 stackPosition, s32 file, s32 line, s32 hit) {
    if (stackPosition < (u32)D_007186B0) {
        D_007186B0 = stackPosition;
        D_00720730 = file;
        D_00720728 = line;
        D_0072072C = hit;
    }
    return 0;
}
