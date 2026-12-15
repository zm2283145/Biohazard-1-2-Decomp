// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB5AC8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: HMAC_cleanup.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5AC8.c. */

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

M2C_UNK EVP_MD_CTX_init(s32);

// src: PES6 src/overlays/https/func_00BB5AC8.c func_00BB5AC8
void HMAC_cleanup(void *ctx) {
    EVP_MD_CTX_init(((HmacCtx *)ctx)->md_ctx);
    EVP_MD_CTX_init(((HmacCtx *)ctx)->i_ctx);
    EVP_MD_CTX_init(((HmacCtx *)ctx)->o_ctx);
    memset_call(ctx + 0x18, 0, 0x40);
}
