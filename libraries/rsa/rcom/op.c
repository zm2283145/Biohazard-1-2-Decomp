// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > op.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0 (op.c).
   op_call: the coder opcode that calls the installed callback with three operands, in mode 1 past the current item's
   first value byte. */

#include "nethttp/rcom-1.1.0/op_ctx.h"

/*
 * Calls the installed handler with the registers and three operands. In
 * mode 1 the current item is advanced by one value byte (len--,
 * data++) for the duration of the call.
 */
/* @bug: in mode 1 with no current item the null item is dereferenced. */
// src: OPENBN src/rcom/op.c op_call
int op_call(OpCtx *ctx, int mode, unsigned int op1, unsigned int op2, unsigned int op3) {
    int status;
    int borrow;
    long val1;
    long val2;
    long val3;
    BER_ITEM *rec = 0;

    if (ctx->callback == 0) {
        return 2;
    }

    val1 = OP_VAL(ctx, op1);
    val2 = OP_VAL(ctx, op2);
    val3 = OP_VAL(ctx, op3);

    if (ctx->cur < 0) {
        ctx->curItem = 0;
    } else {
        ctx->curItem = (&ctx->sk)->arr + ctx->cur;
    }

    borrow = mode == 1;
    if (borrow) {
        rec = ctx->curItem;
        if (rec->len == 0) {
            return 3;
        }
        rec->len--;
        rec->data++;
    }

    status = ctx->callback(ctx, ctx->arg, ctx->regs, val1, val2, val3);

    if (borrow) {
        rec->len++;
        rec->data--;
    }
    return status;
}
