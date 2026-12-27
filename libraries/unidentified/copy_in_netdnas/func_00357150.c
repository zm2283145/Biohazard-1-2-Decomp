// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > unidentified > copy in netdnas > func_00357150.c */
/* netdnas: swaps the byte order of a 32-bit word and of a 16-bit one. */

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

/* Swaps the two bytes of the low 16 bits. */
/* likely: sceInsockHtons (low; Syphon Filter's decomp places these bytes in Sony's libinsck; hton and ntoh swap
   the same way, so nothing here tells them apart) */
// src: SYPHON src/lib/func_00357178.c sceInsock_bswap16
unsigned int func_006C7B48(unsigned int input) {
    /* match: no plain form found; ee-gcc otherwise shifts the input in place and puts the second half first */
    register unsigned int x __asm__("$4") = input;
    register unsigned int r __asm__("$2") = (x << 8) & 0xFF00;
    register unsigned int t __asm__("$3");

    __asm__("" : "+r"(r), "+r"(x));     /* no instruction: finishes the first half before the second */
    t = (x >> 8) & 0xFF;
    return r | t;
}
