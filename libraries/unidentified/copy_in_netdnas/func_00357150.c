// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > unidentified > copy in netdnas > func_00357150.c */
/* netdnas: swaps the byte order of a 32-bit word. */

/* likely: sceInsockHtonl (low; Syphon Filter's decomp places these bytes in Sony's libinsck; hton and ntoh swap
   the same way, so nothing here tells them apart) */
// src: SYPHON src/lib/func_00357150.c sceInsock_bswap32
unsigned int func_006C7B20(unsigned int x) {
    unsigned int r, t;

    /* match: the one-pass loop keeps the first shift ahead of the masked term; without it the two are scheduled the
       other way round */
    do {
        r = x << 24;
    } while (0);
    t = x & 0xFF00;
    t <<= 8;
    r |= t;
    t = x >> 8;
    t &= 0xFF00;
    r |= t;
    t = x >> 24;
    r |= t;
    return r;
}
