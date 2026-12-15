// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > op_load_load.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (op_load.c).
   The coder's register load and its push and pop on the operand stack. */

#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/op_ctx.h"
#include "rcom/r_com.h"

// src: OPENBN ref/rcom-1.1.0/op_load.c op_load
int op_load(OpCtx *ctx, int mode, unsigned int reg, unsigned int lowByte, unsigned int highByte) {
    long *slot;

    if (!(reg & 0x80)) {
        return 2;
    }

    slot = &OP_REG(ctx, reg);

    switch (mode) {
    case 0:
        *slot = (long)(int)(lowByte | (highByte << 8));
        break;
    case 1:
        *slot = (*slot & 0xffff) | ((long)(int)(lowByte | (highByte << 8)) << 16);
        break;
    case 2:
        *slot = ctx->code[ctx->pc++];
        break;
    default:
        return 2;
    }
    return 0;
}

/* Pushes on ctx->stack the n operands of operands[] that have bit 0x80, walking them backwards; the stack
 * grows by 6 words (R_realloc gets stackCap * 8 + 6 bytes). 3 when the allocation fails. */
// src: OPENBN ref/rcom-1.1.0/op_load.c op_push_args
#line 39

/* @bug: the stack's capacity grows by 6 words but R_realloc is given only 6 more bytes, so later pushes write past
   the block. */
int op_push(OpCtx *ctx, unsigned int *operands, int n) {
    unsigned long *buf;
    int i;

    if (ctx->sp + n >= ctx->stackCap) {
        buf = (unsigned long *)R_realloc((char *)ctx->stack, ctx->stackCap * 8 + 6, ctx->stackCap * 8);
        if (buf == 0) {
            return 3;
        }
        ctx->stack = buf;
        ctx->stackCap = ctx->stackCap + 6;
    }

    for (i = n - 1; i >= 0; i--) {
        if (!(operands[i] & 0x80)) {
            continue;
        }
        ctx->stack[ctx->sp++] = OP_VAL(ctx, operands[i]);
    }
    return 0;
}

/* Pops into register (operands[i] & 0xF) each operand with bit 0x80, forwards. 4 when the stack is empty
 * (checked once). */
// src: OPENBN ref/rcom-1.1.0/op_load.c op_pop_args
int op_pop(OpCtx *ctx, unsigned int *operands, int n) {
    int i;

    if (ctx->sp == 0) {
        return 4;
    }
    for (i = 0; i < n; i++) {
        if (!(operands[i] & 0x80)) {
            continue;
        }
        OP_REG(ctx, operands[i]) = ctx->stack[--ctx->sp];
    }
    return 0;
}
