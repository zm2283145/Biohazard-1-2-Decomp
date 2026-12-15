// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA3648.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_sub: signed r = a - b, choosing BN_uadd or BN_usub (larger magnitude first) from the two signs.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA3648.c. */

#include "http/ssleay_091b_types.h"

extern int BN_ucmp(BIGNUM *a, BIGNUM *b);

extern BIGNUM *bn_expand2(BIGNUM *b, int bits);

extern int BN_uadd(BIGNUM *r, BIGNUM *a, BIGNUM *b);

extern int BN_usub(BIGNUM *r, BIGNUM *a, BIGNUM *b);

// src: PES6 src/overlays/https/func_00BA3648.c func_00BA3648
int BN_sub(BIGNUM *r, BIGNUM *a, BIGNUM *b) {
    int max;
    int add = 0;
    int neg = 0;
    BIGNUM *tmp;
    if (a->neg) {
        if (b->neg) {
            tmp = a;
            a = b;
            b = tmp;
        } else {
            add = 1;
            neg = 1;
        }
    } else {
        if (b->neg) {
            add = 1;
            neg = 0;
        }
    }
    if (add) {
        if (!BN_uadd(r, a, b)) {
            return 0;
        }
        r->neg = neg;
        return 1;
    }
    max = (a->top > b->top) ? (a->top) : (b->top);
    if (((max <= r->max) ? (r) : (bn_expand2(r, max))) == 0) {
        return 0;
    }
    if (BN_ucmp(a, b) < 0) {
        if (!BN_usub(r, b, a)) {
            return 0;
        }
        r->neg = 1;
    } else {
        if (!BN_usub(r, a, b)) {
            return 0;
        }
        r->neg = 0;
    }
    return 1;
}
