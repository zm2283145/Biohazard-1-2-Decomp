// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BADEE8.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: crypto_sslc_cipher_ctx_final.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BADEE8.c. */

#include "http/m2c.h"
#include "nethttp/sslc/crypto_ctx.h"

M2C_UNK EVP_CIPHER_CTX_free(s32);

// src: PES6 src/overlays/https/func_00BADEE8.c func_00BADEE8
s32 crypto_sslc_cipher_ctx_final(SslcCryptoCtx *ctx) {
    s32 cipherCtx;

    cipherCtx = ctx->data;
    if (cipherCtx != 0) {
        EVP_CIPHER_CTX_free(cipherCtx);
        ctx->data = 0;
    }
    return 0;
}
