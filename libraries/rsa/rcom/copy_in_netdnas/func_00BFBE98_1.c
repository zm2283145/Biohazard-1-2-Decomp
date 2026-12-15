// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BFBE98_1.c */
/* netdnas: XORs eight bytes of a key or block into the destination and returns it. */

#include "rcom/netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BFBE98.c func_00BFBE98
u8 *func_0073E878(const u8 *source, u8 *destination) {
    s32 i;

    for (i = 0; i < 8; ++i) {
        destination[i] ^= source[i];
    }
    return destination;
}
