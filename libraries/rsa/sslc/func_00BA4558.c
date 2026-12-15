// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA4558.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_CTX_free: wipes the context's scratch numbers and frees the context if it was allocated.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4558.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

extern void BN_clear_free(BIGNUM *a);

// src: PES6 src/overlays/https/func_00BA4558.c func_00BA4558
void BN_CTX_free(BN_CTX *c) {
    int i;
    for (i = 0; i < 12; i++) {
        BN_clear_free(&c->bn[i]);
    }

    if (c->flags & 0x01) {
        R_free((char *)c);
    }
}
