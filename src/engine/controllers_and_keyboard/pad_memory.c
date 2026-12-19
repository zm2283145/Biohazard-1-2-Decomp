/* BOTH GAMES | engine > controllers and keyboard > pad_memory.c */
/* Pad memory. */
#include "common.h"

/* Clears size bytes of memory starting at dst.
   Both games. */
// src: MH1 0x0018E430
void flpad_ram_clear(u32 *dst, s32 size) {
    s32 i;
    s32 rest = size & 3;
    u8 *b;

    for (i = 0; i < size / 4; i++) {
        *dst++ = 0;
    }
    if (rest != 0) {
        b = (u8 *)dst;
        for (i = 0; i < rest; i++) {
            *b++ = 0;
        }
    }
}
