// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BB9180.c */
/* NETHTTP.BIN: library code: OP_CTX_encode.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB9180.c. */

#include "http/m2c.h"

/* a coding operation's context, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ s32 items; /* the BER items serialising writes */
    /* 0x14 */ char unk_14[0x1C];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ char unk_34[0x9C];
    /* 0xD0 */ s32 unk_D0; /* where parsing stood before its last move */
} OpCtx;

s32 BER_ITEMS_encode(s32, s32, s64 *, s32);

s64 BER_ITEMS_recalc_length(s32);

// src: PES6 src/overlays/https/func_00BB9180.c func_00BB9180
s32 OP_CTX_encode(void *ctx, s32 out, s64 *outLength, s32 outSize) {
    s64 length;

    length = BER_ITEMS_recalc_length(((OpCtx *)ctx)->items);
    if (outLength != NULL) {
        *outLength = length;
    }
    if (out == 0) {
        return 0;
    }
    return BER_ITEMS_encode(((OpCtx *)ctx)->items, out, outLength, outSize);
}
