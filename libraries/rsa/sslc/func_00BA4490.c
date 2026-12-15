// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA4490.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_new: allocates an empty number that BN_free may release.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4490.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

// src: PES6 src/overlays/https/func_00BA4490.c func_00BA4490
BIGNUM *BN_new(void) {
    BIGNUM *ret = R_malloc(sizeof(*ret));
    BIGNUM *result = 0;
    if (ret) {
        ret->top = 0;
        ret->flags = 1;
        ret->neg = 0;
        ret->max = 0;
        ret->d = 0;
        result = ret;
    }
    return result;
}
