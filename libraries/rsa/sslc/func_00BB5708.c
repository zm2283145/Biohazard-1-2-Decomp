// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB5708.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: HMAC_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5708.c. */

#include "http/m2c.h"

/* an HMAC context, as far as this reaches it */
typedef struct {
    /* 0x00 */ s32 md;
    /* 0x04 */ s32 md_ctx;
    /* 0x08 */ s32 i_ctx;
    /* 0x0C */ s32 o_ctx;
} HmacCtx;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
s32 memset_call(s32 *, s32, s32) __asm__("memset");

extern s32 memset_call(s32 *, s32, s32);

M2C_UNK EVP_MD_CTX_free(s32);

M2C_UNK R_free(s32 *);

// src: PES6 src/overlays/https/func_00BB5708.c func_00BB5708
void HMAC_free(s32 *ctx) {
    s32 mdCtx;
    s32 innerCtx;
    s32 outerCtx;

    mdCtx = ((HmacCtx *)ctx)->md_ctx;
    if (mdCtx != 0) {
        EVP_MD_CTX_free(mdCtx);
    }
    innerCtx = ((HmacCtx *)ctx)->i_ctx;
    if (innerCtx != 0) {
        EVP_MD_CTX_free(innerCtx);
    }
    outerCtx = ((HmacCtx *)ctx)->o_ctx;
    if (outerCtx != 0) {
        EVP_MD_CTX_free(outerCtx);
    }
    memset_call(ctx, 0, 0x58);
    R_free(ctx);
}
