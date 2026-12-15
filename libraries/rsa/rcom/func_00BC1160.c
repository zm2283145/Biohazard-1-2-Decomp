// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BC1160.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_DIAG_get_stack_low_water_mark: the deepest stack use so far and where it happened; 0x275d before the starting
   address is set.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC1160.c. */

#include "http/types_5.h"

extern s32 D_007186B4[], D_007186B0[], D_00720730[], D_00720728[], D_0072072C[];

// src: PES6 src/overlays/https/func_00BC1160.c func_00BC1160
s32 R_DIAG_get_stack_low_water_mark(s32 *span, s32 *file, s32 *line, s32 *hit) {
    if (!D_007186B4[0]) {
        return 0x275d;
    }
    if (span) {
        *span = D_007186B4[0] - D_007186B0[0];
    }
    if (file) {
        *file = D_00720730[0];
    }
    if (line) {
        *line = D_00720728[0];
    }
    if (hit) {
        *hit = D_0072072C[0];
    }
    return 0;
}
