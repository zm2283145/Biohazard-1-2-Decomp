// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA5600.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_MONT_CTX_new: allocates and initialises a Montgomery context.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA5600.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

typedef struct bn_mont_ctx_st {
    int use_word;
    int ri;
    BIGNUM RR;
    BIGNUM N;
    BIGNUM Ni;
    unsigned long n0;
    int flags;
} BN_MONT_CTX;

extern void BN_MONT_CTX_init(BN_MONT_CTX *ctx);

// src: PES6 src/overlays/https/func_00BA5600.c func_00BA5600
BN_MONT_CTX *BN_MONT_CTX_new() {
    BN_MONT_CTX *ret;
    if ((ret = (BN_MONT_CTX *)R_malloc(sizeof(BN_MONT_CTX))) == 0) {
        return (void *)0;
    }
    BN_MONT_CTX_init(ret);
    ret->flags = 0x01;
    return ret;
}
