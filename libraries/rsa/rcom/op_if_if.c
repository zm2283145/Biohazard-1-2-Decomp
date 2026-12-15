// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > op_if_if.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0 (op_if.c).
   op_if: the coder's conditional jump, call and return. */

#include "nethttp/rcom-1.1.0/op_ctx.h"

/*
 * Compares the operand `op1` with 0 (mode 0 ==, 1 !=, 2 <=, 3 >=, 4 <, 5 >)
 * and, if true, jumps to label `label | labelHi << 8`. Mode 6 saves the pc in a
 * register and jumps (a call), mode 7 sets the pc to the operand (a return).
 */
// src: OPENBN src/rcom/op_if.c op_if
int op_if(OpCtx *ctx, int mode, unsigned int op1, int label, unsigned int labelHi) {
    long operand;
    int cmpResult;
    int geOne;
    int signBit;
    int isZero;

    label = label | (labelHi << 8);

    operand = OP_VAL(ctx, op1);

    geOne = operand >= 1;
    signBit = operand < 0;
    isZero = operand == 0;
    cmpResult = 0;

    switch (mode) {
    case 0:
        cmpResult = isZero;
        break;
    case 1:
        cmpResult = isZero == 0;
        break;
    case 2:
        cmpResult = isZero;
    case 4:
        cmpResult |= signBit;
        break;
    case 3:
        cmpResult = isZero;
    case 5:
        cmpResult |= geOne;
        break;
    case 6:
        cmpResult = 1;
        if (!(op1 & 0x80)) {
            return 2;
        }
        OP_REG(ctx, op1) = ctx->pc;
        break;
    case 7:
        cmpResult = 0;
        ctx->pc = operand;
        break;
    default:
        return 2;
    }

    if (cmpResult) {
        if (label >= ctx->labelCount) {
            return 2;
        }
        ctx->pc = ctx->labels[label];
    }
    return 0;
}
