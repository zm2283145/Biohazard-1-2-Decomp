// cc: ee-gcc2.9-991111+as210 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > op_ctx_code2.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (op_ctx_code.c).
   OP_CTX_code: scans a coder program once, building its label table and allocating its registers. */

#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/op_ctx.h"
#include "rcom/r_com.h"

// src: OPENBN ref/rcom-1.1.0/op_ctx_code.c OP_CTX_code
#line 15

int OP_CTX_code(OpCtx *ctx, unsigned long *code) {
    int maxReg = 0;
    unsigned long word;
    int cursor = 0;
    int status = 0;
    /* the operand fields, cleared for each word and not read in this pass */
    int operand1;
    int operand2;
    int operand3;
    int label;
    int reg;
    int j;
    int cap = 0;
    int highWater = 0;
    unsigned int *labels;

    cap = ctx->labelCount;
    if (cap == 0) {
        labels = (unsigned int *)R_malloc(16);
        cap = 4;
    } else {
        labels = ctx->labels;
        ctx->labels = 0;
    }
    memset(labels, 255, cap * 4);

    ctx->cur = -1;
    ctx->codeLen = 0;
    ctx->code = code;

    for (;;) {
        word = code[cursor++];
        ctx->codeLen++;
        if (word == 0) {
            break;
        }

        operand3 = 0;
        operand2 = 0;
        operand1 = 0;
        label = -1;
        reg = -1;

        switch (word & 0xff) {
        case 16:
        case 17:
        case 18:
        case 19:
            reg = (int)((word >> 16) & 0xffff);
            break;
        case 32:
            label = (int)((word >> 16) & 0xffff);
            break;
        case 146:
            cursor++;
            break;
        default:
            break;
        }

        if (label >= 0) {
            if (cap < label + 1) {
                labels = (unsigned int *)R_realloc((char *)labels, (label + 5) * 4, cap * 4);
                cap = label + 4;
                ctx->labelCount = cap;
                for (j = highWater; j < cap; j++) {
                    labels[j] = 0xffff;
                }
            }
            if (labels[label] != 0xffff) { /* redundant as written */
            }
            labels[label] = cursor;
            if (highWater < label + 1) {
                highWater = label + 1;
            }
        }
        if (reg > maxReg) {
            maxReg = reg;
        }
    }

    ctx->labelCount = highWater;
    if (ctx->labels != 0) {
        R_free(ctx->labels);
    }
    ctx->labels = labels;
    labels = 0;
    maxReg = maxReg + 1;
    ctx->markCount = maxReg;
    if (maxReg > 0) {
        if (ctx->marks != 0) {
            R_free(ctx->marks);
        }
        ctx->marks = (int *)R_malloc(maxReg * 4);
        memset(ctx->marks, 0, maxReg * 4);
    } else {
        ctx->marks = 0;
    }
    status = 0;
    if (labels != 0) {
        R_free(labels);
    }
    return status;
}
