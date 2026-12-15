// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > op_mark_mark.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0 (op_mark.c).
   op_mark: the coder's labels and its moves through the BER item tree. */

#include "nethttp/rcom-1.1.0/op_ctx.h"

/*
 * Modes 0-3 record or jump to labels (mode 1/2 also choose whether the next
 * item goes under or after the current one); modes 8-10 move up to `op2` links
 * from the current item and store in register `op1` how many were taken.
 */
// src: OPENBN src/rcom/op_mark.c op_mark
int op_mark(OpCtx *ctx, int mode, unsigned int op1, unsigned int op2, unsigned int op3) {
    int imm;
    long n = 0;
    long saved = 0;
    BER_ITEM *item = 0;

    if (mode & 8) {
        saved = n = OP_VAL(ctx, op2);
        if (ctx->cur < 0) {
            return 2;
        }
        item = (&ctx->sk)->arr + ctx->cur;
    } else {
        imm = op1 | (op2 << 8);
    }

    switch (mode) {
    case 0:
        ctx->marks[op2 | (op3 << 8)] = ctx->cur;
        return 0;
    case 1:
        ctx->nest = 1;
        goto setmark;
    case 2:
        ctx->nest = 0;
        goto setmark;
    case 3:
        goto setmark;
    case 8:
        while (n > 0 && item->child != 0) {
            item = item->child;
            n--;
        }
        break;
    case 9:
        while (n > 0 && item->parent != 0) {
            item = item->parent;
            n--;
        }
        break;
    case 10:
        while (n > 0 && item->next != 0) {
            item = item->next;
            n--;
        }
        break;
    default:
        return 3;
    }

    if (op1 & 0x80) {
        OP_REG(ctx, op1) = saved - n;
    } else if (n != 0) {
        return 2;
    }
    ctx->cur = item - ctx->sk.arr;
    return 0;

setmark:
    if (op1 != 0) {
        ctx->cur = ctx->marks[op1];
    }
    return 0;
}
