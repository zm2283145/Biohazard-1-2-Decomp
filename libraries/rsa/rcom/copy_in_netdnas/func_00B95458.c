// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00B95458.c */
/* netdnas: compares two byte strings as unsigned values: -1, 0 or 1. */

#include "rcom/netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00B95458.c func_00B95458
s32 func_006C5F90(const u8 *left, const u8 *right, u32 length) {
    u32 i;

    for (i = 0; i < length; ++i) {
        if (left[i] < right[i]) {
            return -1;
        }
        if (right[i] < left[i]) {
            return 1;
        }
    }
    return 0;
}
