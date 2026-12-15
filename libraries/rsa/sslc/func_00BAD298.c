// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > rsa > sslc > func_00BAD298.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   crypto_sslc_digest_final: finishes the digest; only the HMAC path can report failure (10001).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAD298.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB1F80 EVP_DigestFinal
#include "http/rcom_digest.h"

extern int HMAC_Final(HmacContext *ctx, u8 *output, unsigned int *size);

// src: PES6 src/overlays/https/func_00BAD298.c func_00BAD298
s32 crypto_sslc_digest_final(RcomDigest *ctx, u8 *output, unsigned int *size) {
    s32 result = 0;
    if (ctx->type == 3) {
        result = HMAC_Final(ctx->state.hmac, output, size) ? 0 : 10001;
    } else {
        EVP_DigestFinal(ctx->state.plain->digest, output, size);
    }
    return result;
}
