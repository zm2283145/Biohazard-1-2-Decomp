// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA4338.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_free: frees a number's words (unless static) and the header (if allocated), marking it freed first.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4338.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

// src: PES6 src/overlays/https/func_00BA4338.c func_00BA4338
void BN_free(BIGNUM *a) {
    if (a == 0) {
        return;
    }
    if ((a->d != 0) && (!(a->flags & 0x02))) {
        R_free((char *)a->d);
    }
    a->flags |= 0x8000;
    if (a->flags & 0x01) {
        R_free((char *)a);
    }
}
