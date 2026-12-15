// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > unidentified > copy in netdnas > func_00BA4398.c */
/* netdnas: zero-fills a big number's words above its top up to the asked count, growing it first. */

/* the shared donor headers' names for what this file uses; a comment gives the likely name */
#define func_00BA45C8 func_006D4F60 /* bn_expand2 */

#include "http/bignum.h"

/* likely: bn_zexpand (high; same instructions as nethttp's bn_zexpand; name held: already a symbol of the game) */
// src: PES6 src/overlays/https/func_00BA4398.c func_00BA4398
void func_006D4D30(BIGNUM *number, int words) {
    int i;
    if (number->top < words) {
        if (number->max < words) {
            func_006D4F60(number, words);
        }
        for (i = number->top; i < words; i++) {
            number->d[i] = 0;
        }
    }
}
