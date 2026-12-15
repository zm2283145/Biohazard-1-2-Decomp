// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > op_asn1_get.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0 (op_asn1_get.c). op_asn1_get: reads fields of the current BER item into the registers of
   the RCOM interpreter. */

#include <string.h>
#include "nethttp/rcom-1.1.0/op_ctx.h"

/*
 * Mode 0: class and constructed bit, length and tag into the registers named
 * by op1, op2, op3. Mode 1: the integer value of the item into register `op1`, read
 * from a 16-byte copy when `op2` is non-zero (the item is then marked as long
 * form, tag = 2).
 */
/* @bug: when asked to read through a copy, it sets tag 2 on the original item instead of the copy, so the copy keeps
   its own tag. */
// src: OPENBN src/rcom/op_asn1_get.c op_asn1_get
int op_asn1_get(OpCtx *ctx, int mode, unsigned int op1, unsigned int op2, unsigned int op3) {
    BER_ITEM *rec;
    int sel;
    int status;
    unsigned char copy[24];
    BER_ITEM *src;

    if (ctx->cur < 0) {
        return 2;
    }

    rec = (&ctx->sk)->arr + ctx->cur;

    if (mode == 0) {
        if (op1 & 0x80) {
            OP_REG(ctx, op1) = (unsigned char)(rec->flags & 0xc0);
        }
        if (op2 & 0x80) {
            OP_REG(ctx, op2) = (unsigned int)rec->tag;
        }
        if (op3 & 0x80) {
            OP_REG(ctx, op3) = (unsigned char)(rec->flags & 0x2f);
        }
        return 0;
    } else if (mode == 1) {
        if (!(op1 & 0x80)) {
            return 2;
        }
        sel = OP_VAL(ctx, op2);
        if (sel != 0) {
            memcpy(copy, rec, 24);
            rec->tag = 2;
            src = (BER_ITEM *)copy;
        } else {
            src = rec;
        }
        status = BER_ITEM_get_long(src, &OP_REG(ctx, op1));
        return status;
    }
    return 2;
}
