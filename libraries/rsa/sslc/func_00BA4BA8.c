// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BA4BA8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_set_bit: sets bit n, lengthening the number when needed.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4BA8.c. */

#include "http/ssleay_091b_types.h"

extern BIGNUM *bn_expand2(BIGNUM *b, int words);

// src: PES6 src/overlays/https/func_00BA4BA8.c func_00BA4BA8
int BN_set_bit(BIGNUM *a, int n) {
    int i;
    int j;
    int k;
    i = n / 64;
    j = n % 64;
    if (a->top <= i) {
        if ((((i + 1) <= a->max) ? (a) : (bn_expand2(a, i + 1))) == ((void *)0)) {
            return 0;
        }
        for (k = a->top; k < (i + 1); k++) {
            a->d[k] = 0;
        }

        a->top = i + 1;
    }
    a->d[i] |= 1L << j;
    return 1;
}
