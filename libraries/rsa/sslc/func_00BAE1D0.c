// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAE1D0.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: crypto_sslc_digest_set_info.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE1D0.c. */

#include "http/m2c.h"
#include "nethttp/sslc/crypto_ctx.h"

/* the digest behind a context: an HMAC context, whose first word is its EVP_MD */
typedef struct {
    /* 0x00 */ s32 *md;      /* its word 2 is the digest's size */
    /* 0x04 */ char unk_04[0x10];
    /* 0x14 */ s32 unk_14;
} Digest;

// src: PES6 src/overlays/https/func_00BAE1D0.c func_00BAE1D0
s32 crypto_sslc_digest_set_info(void *ctx, s32 id, s32 *value) {
    s32 status;

    status = 0;
    if (id == 1) {
        ((Digest *)((SslcCryptoCtx *)ctx)->data)->unk_14 = (s32)*value;
    } else if (id == 0xB) {
        ((Digest *)((SslcCryptoCtx *)ctx)->data)->md[2] = (s32)*value;
    } else {
        status = 0x2722;
    }
    return status;
}
