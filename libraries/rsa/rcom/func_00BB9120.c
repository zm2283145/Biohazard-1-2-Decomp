// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BB9120.c */
/* NETHTTP.BIN: library code: OP_CTX_reset.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB9120.c. */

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

/* match: the calls go through labels so that gcc cannot use its built-in functions */
s32 memset_call(s32 *, s32, s32) __asm__("memset");

extern s32 memset_call(s32 *, s32, s32);

extern void BER_ITEMS_SK_init(void *, s32, s32, s32);

M2C_UNK BER_ITEMS_SK_free(void *);

// src: PES6 src/overlays/https/func_00BB9120.c func_00BB9120
void OP_CTX_reset(void *ctx) {
    void *itemStack;

    itemStack = ctx + 8;
    BER_ITEMS_SK_free(itemStack);
    BER_ITEMS_SK_init(itemStack, 0, 0, 0);
    ((OpCtx *)ctx)->unk_30 = 0;
    ((OpCtx *)ctx)->unk_D0 = -1;
    memset_call(ctx + 0x48, 0, 0x80);
}
