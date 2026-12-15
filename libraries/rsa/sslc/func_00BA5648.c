// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA5648.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BN_MONT_CTX_init.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA5648.c. */

#include "http/m2c.h"

/* a Montgomery context, as far as this reaches it (SSLeay's BN_MONT_CTX) */
typedef struct {
    /* 0x00 */ s32 ri;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 RR[0x14];
    /* 0x20 */ u8 N[0x14];
    /* 0x34 */ u8 Ni[0x14];
    /* 0x48 */ char unk_48[0x8];
    /* 0x50 */ s32 flags; /* 1: allocated, so BN_MONT_CTX_free frees it */
} MontCtx;

extern void BN_init(s32);

// src: PES6 src/overlays/https/func_00BA5648.c func_00BA5648
void BN_MONT_CTX_init(s32 mont) {
    ((MontCtx *)mont)->ri = 0;
    ((MontCtx *)mont)->unk_08 = 0;
    BN_init(mont + 0xC);
    BN_init(mont + 0x20);
    BN_init(mont + 0x34);
    ((MontCtx *)mont)->flags = 0;
}
