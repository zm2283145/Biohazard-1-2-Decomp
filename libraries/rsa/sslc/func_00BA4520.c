// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA4520.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_CTX_init: clears a context of scratch numbers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4520.c. */

typedef unsigned int size_t;

extern void *memset(void *, int, size_t);

typedef struct bignum_ctx {
    int tos;
    unsigned char reserved_0004[260];
    int flags;
    unsigned char reserved_010c[4];
} BN_CTX;

// src: PES6 src/overlays/https/func_00BA4520.c func_00BA4520
void BN_CTX_init(BN_CTX *ctx) {
    memset(ctx, 0, sizeof(BN_CTX));
    ctx->tos = 0;
    ctx->flags = 0;
}
