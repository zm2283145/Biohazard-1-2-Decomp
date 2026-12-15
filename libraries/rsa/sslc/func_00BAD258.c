// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > rsa > sslc > func_00BAD258.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   crypto_sslc_digest_update: feeds data into the digest, through HMAC_Update for an HMAC context (type 3) and
   EVP_DigestUpdate otherwise.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAD258.c. */

#include "http/rcom_digest.h"

extern void HMAC_Update(HmacContext *ctx, const u8 *data, int length);

extern void EVP_DigestUpdate(void *ctx, const void *data, u32 length);

// src: PES6 src/overlays/https/func_00BAD258.c func_00BAD258
s32 crypto_sslc_digest_update(RcomDigest *ctx, const u8 *data, s32 length) {
    if (ctx->type == 3) {
        HMAC_Update(ctx->state.hmac, data, length);
    } else {
        EVP_DigestUpdate(ctx->state.plain->digest, data, length);
    }
    return 0;
}
