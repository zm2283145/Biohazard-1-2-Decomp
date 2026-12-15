// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BB91F8.c */
/* netdnas: parses BER bytes into an operation context's item stack, remembering where it stood when the position
   moved. */

#include "ssl/netdnas_sslc.h"

extern s32 func_006D2378(s32 *stack, void *buffer, s32 length, s32 mode); /* BER_parse */

/* likely: OP_CTX_decode (high; same instructions as nethttp's OP_CTX_decode; name held: already a symbol of the
   game) */
// src: PES6 src/overlays/https/func_00BB91F8.c func_00BB91F8
s32 func_006E91E8(SslcOpCtx *op, void *buffer, s32 length, s32 mode) {
    s32 before = op->unk08;
    s32 result = func_006D2378(&op->unk08, buffer, length, mode);
    if (result == 0 && before != op->unk08) {
        op->unkD0 = before;
    }
    return result;
}
