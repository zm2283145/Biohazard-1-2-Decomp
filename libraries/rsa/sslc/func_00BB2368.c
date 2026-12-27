// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BB2368.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: DSA_free_internal.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2368.c. */

#include "http/m2c.h"

/* a DSA key, in SSLeay's layout */
typedef struct {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ s32 p;
    /* 0x10 */ s32 q;
    /* 0x14 */ s32 g;
    /* 0x18 */ s32 pub_key;
    /* 0x1C */ s32 priv_key;
    /* 0x20 */ s32 kinv;
    /* 0x24 */ s32 r;
    /* 0x28 */ s32 flags;
    /* 0x2C */ s32 method_mont_p;
    /* 0x30 */ s32 references;
} DsaKey;

extern void BN_clear_free(s32);

M2C_UNK BN_MONT_CTX_free(s32);

s32 R_locked_add(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

M2C_UNK R_free(void *);

char D_0071C160[64] =
    "./pubkey/dsa/../../pubkey/dsa/dsa_lib.c\0"
    "./err/../err/err.c";

// src: PES6 src/overlays/https/func_00BB2368.c func_00BB2368
void DSA_free_internal(void *dsa) {
    s32 p;
    s32 q;
    s32 g;
    s32 pubKey;
    s32 privKey;
    s32 kinv;
    s32 r;
    s32 montP;

    if (dsa != NULL) {
        if (R_locked_add(dsa + 0x30, -1, 8, ((void *)D_0071C160), 0x45) <= 0) {
            p = ((DsaKey *)dsa)->p;
            if (p != 0) {
                BN_clear_free(p);
            }
            q = ((DsaKey *)dsa)->q;
            if (q != 0) {
                BN_clear_free(q);
            }
            g = ((DsaKey *)dsa)->g;
            if (g != 0) {
                BN_clear_free(g);
            }
            pubKey = ((DsaKey *)dsa)->pub_key;
            if (pubKey != 0) {
                BN_clear_free(pubKey);
            }
            privKey = ((DsaKey *)dsa)->priv_key;
            if (privKey != 0) {
                BN_clear_free(privKey);
            }
            kinv = ((DsaKey *)dsa)->kinv;
            if (kinv != 0) {
                BN_clear_free(kinv);
            }
            r = ((DsaKey *)dsa)->r;
            if (r != 0) {
                BN_clear_free(r);
            }
            montP = ((DsaKey *)dsa)->method_mont_p;
            if (montP != 0) {
                BN_MONT_CTX_free(montP);
            }
            R_free(dsa);
        }
    }
}
