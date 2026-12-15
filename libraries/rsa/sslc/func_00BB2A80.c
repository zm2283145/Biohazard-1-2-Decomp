// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB2A80.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_ENCODE_CTX_new: allocates a cleared base64 context.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2A80.c. */

#include "http/m2c.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
s32 memset_call(s32 *, s32, s32) __asm__("memset");

extern s32 memset_call(s32 *, s32, s32);

extern void ERR_put_error(s32, s32, s32, s32, s32);

s32 *R_malloc(M2C_UNK);

// src: PES6 src/overlays/https/func_00BB2A80.c func_00BB2A80
s32 *EVP_ENCODE_CTX_new(void) {
    s32 *ctx;

    ctx = R_malloc(0x60);
    if (ctx == NULL) {
        ERR_put_error(6, 0x72, 0x21, 0, 0);
        return NULL;
    }
    memset_call(ctx, 0, 0x60);
    return ctx;
}
