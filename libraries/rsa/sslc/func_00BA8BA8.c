// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA8BA8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_mod_mul: (a * b) mod m through a scratch number, squaring when both operands are the same.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA8BA8.c. */

#include "http/ssleay_091b_types.h"

extern int BN_mod(BIGNUM *rem, BIGNUM *m, BIGNUM *d, BN_CTX *ctx);

extern int BN_mul(BIGNUM *r, BIGNUM *a, BIGNUM *b, BN_CTX *ctx);

extern int BN_sqr(BIGNUM *r, BIGNUM *a, BN_CTX *ctx);

// src: PES6 src/overlays/https/func_00BA8BA8.c func_00BA8BA8
int BN_mod_mul(BIGNUM *ret, BIGNUM *a, BIGNUM *b, BIGNUM *m, BN_CTX *ctx) {
    BIGNUM *t;
    int r = 0;
    t = &ctx->bn[ctx->tos++];
    if (a == b) {
        if (!BN_sqr(t, a, ctx)) {
            goto err;
        }
    } else {
        if (!BN_mul(t, a, b, ctx)) {
            goto err;
        }
    }
    if (!BN_mod(ret, t, m, ctx)) {
        goto err;
    }
    r = 1;
err:
    ctx->tos--;

    return r;
}
