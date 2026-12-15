// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAD2E8.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: crypto_sslc_dh_key_exch_init.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAD2E8.c. */

#include "http/m2c.h"
#include "nethttp/sslc/crypto_ctx.h"

extern s32 PK_METH_dh(void);

M2C_UNK PK_CTX_set(s32, s32, s32, M2C_UNK, M2C_UNK);

M2C_UNK R_EITEMS_add(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, M2C_UNK, M2C_UNK);

extern s32 R_rand_get_default(void);

// src: PES6 src/overlays/https/func_00BAD2E8.c func_00BAD2E8
s32 crypto_sslc_dh_key_exch_init(SslcCryptoCtx *ctx, s32 params) {
    s32 status;

    status = 0;
    if (params == 0) {
        status = 0x2721;
    } else if (ctx->data == 0) {
        status = 0x2722;
    } else {
        R_EITEMS_add(params, 1, 2, 0, R_rand_get_default(), 0, 0);
        PK_CTX_set(ctx->data, PK_METH_dh(), params, 0, 0);
    }
    return status;
}
