// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > op_ctx_code.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (op_ctx_code.c).
   OP_CTX_free: frees a coder context's items, tables and stack, and the context if it was allocated. */

#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/op_ctx.h"
#include "rcom/r_com.h"

/* Frees the item vector, the three buffers and, if flags has 1, the context itself. */
/* A pass over the code words that OP_CTX_run will execute: builds the label table (opcode 0x20,
 * label N in the high 16 bits: labels[N] = the index of the word; the table grows with R_realloc and
 * the gaps hold 0xFFFF) and counts the registers used (opcodes 0x10-0x13), allocating ctx->marks
 * with one zeroed word per register. Opcode 0x92 has one more argument word. ctx->codeLen gets the
 * number of words scanned. */
// src: OPENBN ref/rcom-1.1.0/op_ctx_code.c OP_CTX_free
#line 115

void OP_CTX_free(OpCtx *ctx) {
    BER_ITEMS_SK_free(&ctx->sk);
    if (ctx->marks != 0) {
        R_free(ctx->marks);
    }
    if (ctx->labels != 0) {
        R_free(ctx->labels);
    }
    if (ctx->stack != 0) {
        R_free(ctx->stack);
    }
    if (ctx->flags & 0x1) {
        R_free(ctx);
    }
}
