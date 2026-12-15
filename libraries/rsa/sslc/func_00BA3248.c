// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA3248.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BN_add.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA3248.c. */

#include "http/ssleay_091b_types.h"

extern int BN_ucmp(BIGNUM *a, BIGNUM *b);

extern int BN_uadd(BIGNUM *r, BIGNUM *a, BIGNUM *b);

extern int BN_usub(BIGNUM *r, BIGNUM *a, BIGNUM *b);

// src: PES6 src/overlays/https/func_00BA3248.c func_00BA3248
int BN_add(BIGNUM *r, BIGNUM *a, BIGNUM *b) {
    BIGNUM *tmp;
    if (a->neg ^ b->neg) {
        if (a->neg) {
            tmp = a;
            a = b;
            b = tmp;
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
    if (a->neg) {
        r->neg = 1;
    } else {
        r->neg = 0;
    }
    if (!BN_uadd(r, a, b)) {
        return 0;
    }
    return 1;
}
