// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB1F80.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_DigestFinal: writes the digest and its size and wipes the state.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB1F80.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB1F80 EVP_DigestFinal
#include "http/rcom_digest.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
void *memset_call(void *buffer, s32 value, u32 size) __asm__("memset");

extern void *memset_call(void *buffer, s32 value, u32 size);

// src: PES6 src/overlays/https/func_00BB1F80.c func_00BB1F80
void EVP_DigestFinal(RcomEvpDigest *ctx, u8 *output, u32 *size) {
    ctx->method->final(output, ctx->state);
    if (size) {
        *size = ctx->method->md_size;
    }
    memset_call(ctx->state, 0, ctx->stateSize);
}
