// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB48D0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: EVP_MD_CTX_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB48D0.c. */

#include "http/m2c.h"

/* a digest context, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s32 size;
    /* 0x0C */ s32 *md_data;
} EvpMdCtx;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
s32 memset_call(s32 *, s32, s32) __asm__("memset");

extern s32 memset_call(s32 *, s32, s32);

M2C_UNK R_free(s32 *);

// src: PES6 src/overlays/https/func_00BB48D0.c func_00BB48D0
void EVP_MD_CTX_free(s32 *ctx) {
    s32 *mdData;

    mdData = ((EvpMdCtx *)ctx)->md_data;
    if (mdData != NULL) {
        memset_call(mdData, 0, ((EvpMdCtx *)ctx)->size);
        R_free(((EvpMdCtx *)ctx)->md_data);
    }
    R_free(ctx);
}
