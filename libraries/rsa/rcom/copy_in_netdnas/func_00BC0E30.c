// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BC0E30.c */
/* netdnas: passes seed bytes to a random generator; -1 without one. */

#include "http/byte_source.h"

/* likely: R_rand_seed (high; same instructions as nethttp's R_rand_seed; name held: already a symbol of the game) */
// src: PES6 src/overlays/https/func_00BC0E30.c func_00BC0E30
s32 func_006F0DE8(HttpsByteSource *source, const void *buffer, u32 size) {
    if (!source || !source->update) {
        return -1;
    }
    return source->update(source, buffer, size);
}
