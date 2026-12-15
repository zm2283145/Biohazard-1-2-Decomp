// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA84F8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: bn_mont_ctx_free_word.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA84F8.c. */

#include "http/m2c.h"

/* the word method's Montgomery context */
typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ s32 mont;
    /* 0x14 */ void *unk_14;
    /* 0x18 */ void *unk_18;
} BnMontWord;

M2C_UNK BN_MONT_CTX_free(s32);

M2C_UNK R_free(void *);

// src: PES6 src/overlays/https/func_00BA84F8.c func_00BA84F8
s32 bn_mont_ctx_free_word(BnMontWord *ctx) {
    void *buffer14;
    void *buffer18;

    BN_MONT_CTX_free(ctx->mont);
    buffer14 = ctx->unk_14;
    if (buffer14 != NULL) {
        R_free(buffer14);
    }
    buffer18 = ctx->unk_18;
    if (buffer18 != NULL) {
        R_free(buffer18);
    }
    R_free(ctx);
    return 0;
}
