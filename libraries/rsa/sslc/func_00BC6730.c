// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BC6730.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: RSA_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC6730.c. */

#include "http/m2c.h"

/* an RSA key, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s32 eitems;
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ s32 pk_ctx;
    /* 0x10 */ s32 references;
    /* 0x14 */ char unk_14[0x4];
    /* 0x18 */ void *extra_buf;
} RsaKey;

M2C_UNK PK_CTX_free(s32);

M2C_UNK R_EITEMS_free(s32);

s32 R_locked_add(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

M2C_UNK R_free(void *);

char D_0071D7A8[40] = "./pubkey/rsa/../../pubkey/rsa/rsa_pk.c";

// src: PES6 src/overlays/https/func_00BC6730.c func_00BC6730
void RSA_free(void *rsa) {
    s32 pkCtx;
    s32 eitems;
    void *extraBuf;

    if (rsa != NULL) {
        if (R_locked_add(rsa + 0x10, -1, 9, ((void *)D_0071D7A8), 0xDB) <= 0) {
            pkCtx = ((RsaKey *)rsa)->pk_ctx;
            if (pkCtx != 0) {
                PK_CTX_free(pkCtx);
            }
            eitems = ((RsaKey *)rsa)->eitems;
            if (eitems != 0) {
                R_EITEMS_free(eitems);
            }
            extraBuf = ((RsaKey *)rsa)->extra_buf;
            if (extraBuf != NULL) {
                R_free(extraBuf);
            }
            R_free(rsa);
        }
    }
}
