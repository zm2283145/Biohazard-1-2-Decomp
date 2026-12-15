// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA3E08.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_mod: the remainder of m / d, through BN_div with no quotient.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA3E08.c. */

#include "http/ssleay_091b_types.h"

extern int BN_div(BIGNUM *dv, BIGNUM *rm, BIGNUM *num, BIGNUM *divisor, BN_CTX *ctx);

// src: PES6 src/overlays/https/func_00BA3E08.c func_00BA3E08
int BN_mod(BIGNUM *rem, BIGNUM *m, BIGNUM *d, BN_CTX *ctx) {
    return BN_div((void *)0, rem, m, d, ctx);
}
