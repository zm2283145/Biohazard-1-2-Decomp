// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BB48D0.c */
/* netdnas: clears and frees a digest context. */

/* the shared donor headers' names for what this file uses; a comment gives the likely name */
#define func_001C48E8 memset
#define func_00BC0A88 func_006F0A40 /* R_free */

#include "http/hmac_state.h"

/* likely: EVP_MD_CTX_free (high; same instructions as nethttp's EVP_MD_CTX_free; name held: already a symbol of the
   game) */
// src: PES6 src/overlays/https/func_00BB48D0.c func_00BB48D0
void func_006E4D98(RcomEvpDigest *ctx) {
    if (ctx->state) {
        memset(ctx->state, 0, ctx->stateSize);
        func_006F0A40(ctx->state);
    }
    func_006F0A40(ctx);
}
