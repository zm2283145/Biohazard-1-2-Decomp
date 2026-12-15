// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAD6F0_1.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: crypto_sslc_decrypt.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAD6F0.c. */

#include "http/m2c.h"
#include "nethttp/sslc/crypto_ctx.h"

M2C_UNK EVP_EncryptUpdate(s32, s32, s32, s32, s32);

/* decrypting uses the same update: the context's cipher already holds the direction */
// src: PES6 src/overlays/https/func_00BAD6F0.c func_00BAD6F0
s32 crypto_sslc_decrypt(SslcCryptoCtx *ctx, s32 in, s32 inLength, s32 out, s32 outLength) {
    EVP_EncryptUpdate(ctx->data, out, outLength, in, inLength);
    return 0;
}
