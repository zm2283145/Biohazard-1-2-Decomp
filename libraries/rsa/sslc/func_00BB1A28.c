// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BB1A28.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: DH_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB1A28.c. */

#include "http/m2c.h"

/* a Diffie-Hellman object, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s32 eitems;
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ s32 pk_ctx;
    /* 0x10 */ s32 references;
} DhKey;

M2C_UNK PK_CTX_free(s32);

M2C_UNK R_EITEMS_free(s32);

s32 R_locked_add(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

M2C_UNK R_free(void *);

char D_0071C110[80] =
    "./pubkey/dh/../../pubkey/dh/dh_meth.c\0\0\0"
    "DSA part of RCOM 1.1.0 06-Mar-2001";

// src: PES6 src/overlays/https/func_00BB1A28.c func_00BB1A28
void DH_free(void *dh) {
    s32 pkCtx;
    s32 eitems;

    if (dh != NULL) {
        if (R_locked_add(dh + 0x10, -1, 0x17, ((void *)D_0071C110), 0x70) <= 0) {
            pkCtx = ((DhKey *)dh)->pk_ctx;
            if (pkCtx != 0) {
                PK_CTX_free(pkCtx);
            }
            eitems = ((DhKey *)dh)->eitems;
            if (eitems != 0) {
                R_EITEMS_free(eitems);
            }
            R_free(dh);
        }
    }
}
