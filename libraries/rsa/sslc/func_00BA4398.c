// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BA4398.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   bn_zexpand: raises the number's word array to at least words entries, zeroing the new ones, without changing its
   length. */

/* the shared headers below still use these donor placeholders */
#define func_00BA45C8 bn_expand2
#include "http/bignum.h"

/* @bug: bn_expand2's failure is not checked, so after a failed allocation the zeros are written past the old words. */
// src: PES6 src/overlays/https/func_00BA4398.c func_00BA4398
void bn_zexpand(BIGNUM *number, int words) {
    int i;
    if (number->top < words) {
        if (number->max < words) {
            bn_expand2(number, words);
        }
        for (i = number->top; i < words; i++) {
            number->d[i] = 0;
        }
    }
}
