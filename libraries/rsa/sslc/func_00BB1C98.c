// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB1C98.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: DH_generate_key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB1C98.c. */

#include "http/m2c.h"

/* a Diffie-Hellman object, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s32 eitems;
    /* 0x08 */ s32 method;
    /* 0x0C */ s32 pk_ctx;
    /* 0x10 */ s32 references;
    /* 0x14 */ s32 flags; /* 0x100: the PK context has been set up */
} DhKey;

M2C_UNK PK_CTX_set(s32, s32, s32, M2C_UNK, M2C_UNK);

s32 PK_phase1(s32, M2C_UNK);

// src: PES6 src/overlays/https/func_00BB1C98.c func_00BB1C98
s32 DH_generate_key(DhKey *dh) {
    s32 flags;

    flags = dh->flags;
    if (!(flags & 0x100)) {
        dh->flags = (s32)(flags | 0x100);
        PK_CTX_set(dh->pk_ctx, dh->method, dh->eitems, 0, 0);
    }
    return PK_phase1(dh->pk_ctx, 0) == 0;
}
