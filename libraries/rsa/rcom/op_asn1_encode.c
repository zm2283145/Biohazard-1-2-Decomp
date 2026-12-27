// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > rcom > op_asn1_encode.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0 (op.c).
   op_asn1_encode: the coder opcode that creates or changes a BER item, from the callback, an integer, a boolean or
   immediate values. */

/* the donor headers' and sources' names for these */
#define s_derFalse D_0071D1E8
#define s_derTrue D_0071D1E0
#include "nethttp/rcom-1.1.0/op_ctx.h"

extern const unsigned char s_derTrue[1];

extern const unsigned char s_derFalse[1];

const unsigned char D_0071D1E0[1] = {
    0xFF,
};

const unsigned char D_0071D1E8[1] = {
    0,
};

/*
 * Builds or updates a BER item. Without bit 3 of `mode` a new item is
 * allocated and finally linked to the tree (under the current item if
 * nest is set, otherwise after it); with bit 3 the current item is
 * changed in place.
 */
/* @bug: mode 4 returns before the new boolean item is linked into the tree. */
// src: OPENBN src/rcom/op.c op_asn1_encode
int op_asn1_encode(OpCtx *ctx, int mode, unsigned int op1, unsigned int op2, unsigned int op3) {
    int status;
    int idx;
    long val1;
    long val2;
    long val3;
    BER_ITEM *item;
    BER_ITEM *prev;

    val1 = OP_VAL(ctx, op1);
    val2 = OP_VAL(ctx, op2);
    val3 = OP_VAL(ctx, op3);

    if (!(mode & 8)) {
        status = BER_ITEMS_SK_get(&ctx->sk, &idx);
        if (status != 0) {
            return status;
        }
        item = (&ctx->sk)->arr + idx;
    } else {
        if (ctx->cur < 0) {
            return 2;
        }
        item = (&ctx->sk)->arr + ctx->cur;
    }

    switch (mode) {
    case 0:
        ctx->curItem = item;
        if (ctx->callback == 0) {
            return 4;
        }
        status = ctx->callback(ctx, ctx->arg, ctx->regs, val1, val2, val3);
        break;
    case 1:
        ctx->curItem = item;
        if (ctx->callback == 0) {
            return 4;
        }
        status = ctx->callback(ctx, ctx->arg, ctx->regs, 2, val1, val2);
        if (item->len != 0) {
            if ((unsigned char)(item->data[0] & 0x80)) {
                BER_ITEM_set_prefix_byte(item, 0);
            }
        }
        break;
    case 2:
        BER_ITEM_set_all(item, val1, val2, 0, 0, val3, 0);
        break;
    case 3:
        BER_ITEM_set_long(item, val1, 0);
        break;
    case 4:
        BER_ITEM_set_all(item, 0, 1, val1 ? s_derTrue : s_derFalse, 1, 0, 0);
        return 0;
    case 8:
        item->tag = val1;
        item->flags = (val2 & 0xc0) | (val3 & 0x2f);
        return 0;
    case 9:
        BER_ITEM_set_prefix_byte(item, val1);
        return 0;
    default:
        return 3;
    }

    if (!(mode & 8)) {
        if (ctx->cur >= 0) {
            prev = (&ctx->sk)->arr + ctx->cur;
            if (ctx->nest) {
                BER_ITEMS_under(prev, item);
            } else {
                BER_ITEMS_append(prev, item);
            }
        }
        ctx->cur = idx;
        ctx->nest = 0;
    }
    return 0;
}
