// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA4690.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_dup: a new copy of a number.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4690.c. */

#include "http/ssleay_091b_types.h"

extern BIGNUM *BN_new();

extern BIGNUM *BN_copy(BIGNUM *a, BIGNUM *b);

// src: PES6 src/overlays/https/func_00BA4690.c func_00BA4690
BIGNUM *BN_dup(BIGNUM *a) {
    BIGNUM *r;
    r = BN_new();
    if (r == 0) {
        return (void *)0;
    }
    return (BIGNUM *)BN_copy(r, a);
}
