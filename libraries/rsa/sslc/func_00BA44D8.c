// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA44D8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_CTX_new: allocates and initialises a context of scratch numbers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA44D8.c. */

#include "nethttp/sslc/mem.h"

typedef struct {
    int tos;
    unsigned char bignums[260];
    int flags;
    unsigned char reserved10c[4];
} BN_CTX;

extern void BN_CTX_init(BN_CTX *);

// src: PES6 src/overlays/https/func_00BA44D8.c func_00BA44D8
BN_CTX *BN_CTX_new(void) {
    BN_CTX *ctx = (BN_CTX *)R_malloc(sizeof(BN_CTX));
    if (!ctx) {
        return (void *)0;
    }
    BN_CTX_init(ctx);
    ctx->flags = 1;
    return ctx;
}
