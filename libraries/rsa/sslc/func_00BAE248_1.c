// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAE248_1.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: crypto_sslc_rsa_ctx_final.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE248.c. */

#include "http/m2c.h"
#include "nethttp/sslc/crypto_ctx.h"

M2C_UNK PK_CTX_free(s32);

// src: PES6 src/overlays/https/func_00BAE248.c func_00BAE248
s32 crypto_sslc_rsa_ctx_final(SslcCryptoCtx *ctx) {
    s32 pkCtx;

    pkCtx = ctx->data;
    if (pkCtx != 0) {
        PK_CTX_free(pkCtx);
    }
    return 0;
}
