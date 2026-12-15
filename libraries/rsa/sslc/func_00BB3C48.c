// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB3C48.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_CIPHER_CTX_init: resets a cipher context and (re)allocates the cipher's private data.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3C48.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free
#include "http/evp_cipher_state.h"

// src: PES6 src/overlays/https/func_00BB3C48.c func_00BB3C48
/* match: the calls go through labels so that gcc cannot use its built-in functions */
void *memset_call(void *, s32, u32) __asm__("memset");

s32 EVP_CIPHER_CTX_init(CipherState *ctx) {
    ctx->used = 0;
    ctx->encrypt = 1;
    memset_call(ctx->originalIv, 0, 32);
    memset_call(ctx->iv, 0, 32);
    memset_call(ctx->buffer, 0, 32);
    ctx->position = 0;
    if (ctx->cipher && ctx->contextSize != ctx->cipher->contextSize) {
        if (ctx->algorithmData) {
            memset_call(ctx->algorithmData, 0, ctx->contextSize);
            R_free(ctx->algorithmData);
        }
        ctx->algorithmData = R_malloc(ctx->cipher->contextSize);
        if (!ctx->algorithmData) {
            ERR_put_error(6, 108, 33, 0, 0);
            return 0;
        }
        ctx->contextSize = ctx->cipher->contextSize;
    }
    if (ctx->algorithmData) {
        memset_call(ctx->algorithmData, 0, ctx->contextSize);
    }
    ctx->total = ctx->flags = 0;
    return 1;
}
