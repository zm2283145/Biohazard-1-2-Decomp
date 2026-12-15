// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB42C0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: EVP_CIPHER_CTX_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB42C0.c. */

#include "nethttp/sslc/mem.h"
#include "http/m2c.h"

/* a cipher context, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x78];
    /* 0x78 */ void *cipher_data;
} EvpCipherCtx;

extern void EVP_CIPHER_CTX_cleanup(s32 *);

// src: PES6 src/overlays/https/func_00BB42C0.c func_00BB42C0
void EVP_CIPHER_CTX_free(void *ctx) {
    void *cipherData;

    EVP_CIPHER_CTX_cleanup(ctx);
    cipherData = ((EvpCipherCtx *)ctx)->cipher_data;
    if (cipherData != NULL) {
        R_free(cipherData);
    }
    R_free(ctx);
}
