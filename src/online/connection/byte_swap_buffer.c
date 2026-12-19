/* BOTH GAMES | online > connection > byte_swap_buffer.c */
/* Reversing a buffer's bytes (byte order).
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cngmsg07.c. */
#include "capcom/types_4.h"

/* Reverses the order of n bytes in a buffer.
   Both games. */
// src: MH1 0x0022C9E0
void swapb(u8 *buf, int n) {
    int i = 0;
    u8 t;
    for (; i < (n / 2); i++) {
        t = buf[i];
        buf[i] = buf[(n - 1) - i];
        buf[(n - 1) - i] = t;
    }
}
