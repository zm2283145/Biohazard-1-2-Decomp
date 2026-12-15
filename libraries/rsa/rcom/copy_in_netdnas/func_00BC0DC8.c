// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BC0DC8.c */
/* netdnas: makes the given generator the default random generator. */

/* the shared donor headers' names for what this file uses; a comment gives the likely name */
#define func_00BC0F80 func_006F0F38
#define func_00BC1088 func_006F1040

#include "http/byte_source.h"

/* likely: R_rand_set_default (high; same instructions as nethttp's R_rand_set_default; name held: already a symbol
   of the game) */
// src: PES6 src/overlays/https/func_00BC0DC8.c func_00BC0DC8
s32 func_006F0D80(const HttpsByteSource *source) {
    HttpsByteSource *current = func_006F1040();
    func_006F0F38(current);
    *current = *source;
    return 0;
}
