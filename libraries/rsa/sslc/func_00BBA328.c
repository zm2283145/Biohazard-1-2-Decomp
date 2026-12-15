// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BBA328.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: EVP_PKEY_save_parameters.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA328.c. */

#include "http/m2c.h"

/* a key pair, as far as this reaches it (SSLeay's EVP_PKEY) */
typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ s32 pkey; /* the RSA, DSA or DH key */
    /* 0x10 */ s32 save_parameters;
} EvpPkey;

// src: PES6 src/overlays/https/func_00BBA328.c func_00BBA328
s32 EVP_PKEY_save_parameters(void *pkey, s32 mode) {
    s32 previous;

    if (((EvpPkey *)pkey)->type == 0x74) {
        previous = ((EvpPkey *)pkey)->save_parameters;
        if (mode >= 0) {
            ((EvpPkey *)pkey)->save_parameters = mode;
            return previous;
        }
        return previous;
    }
    return 0;
}
