/* BOTH GAMES | online > connection > byte_swap_halfword.c */
/* Byte-swapping a halfword for the network.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cngmsg04.c. */
#include "capcom/types_4.h"

void swapb(u8 *buf, int n);

/* Returns a 16-bit value with its two bytes swapped.
   Both games. */
// src: MH1 0x0022CB50
u16 CngNetSwapByteU16(u16 v) {
    u16 b = v;

    swapb((u8 *)&b, 2);
    return b;
}
