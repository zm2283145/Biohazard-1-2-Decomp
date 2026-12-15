// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BB5708.c */
/* netdnas: frees an HMAC context and its digest contexts. */

/* the shared donor headers' names for what this file uses; a comment gives the likely name */
#define func_001C48E8 memset
#define func_00BB48D0 func_006E4D98 /* EVP_MD_CTX_free */
#define func_00BC0A88 func_006F0A40 /* R_free */

#include "http/hmac_state.h"

/* likely: HMAC_free (high; same instructions as nethttp's HMAC_free; name held: already a symbol of the game) */
// src: PES6 src/overlays/https/func_00BB5708.c func_00BB5708
void func_006E56F8(HmacContext *ctx) {
    if (ctx->working) {
        func_006E4D98(ctx->working);
    }
    if (ctx->inner) {
        func_006E4D98(ctx->inner);
    }
    if (ctx->outer) {
        func_006E4D98(ctx->outer);
    }
    memset(ctx, 0, sizeof(*ctx));
    func_006F0A40(ctx);
}
