// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCD378.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: ssl_cert_new.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD378.c. */

#include "http/m2c.h"

/* a connection's certificates, as far as this reaches them */
typedef struct {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ void *key; /* starts at the first of the key slots, at 0x40 */
    /* 0x08 */ char unk_08[0x64];
    /* 0x6C */ s32 references;
} SslcCert;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
M2C_UNK memset_call(void *, M2C_UNK, M2C_UNK) __asm__("memset");

M2C_UNK ERR_put_error(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

void *R_malloc(M2C_UNK);

// src: PES6 src/overlays/https/func_00BCD378.c func_00BCD378
void *ssl_cert_new(void) {
    void *cert;

    cert = R_malloc(0x70);
    if (cert == NULL) {
        ERR_put_error(0x14, 0xA3, 0x21, 0, 0);
        return NULL;
    }
    memset_call(cert, 0, 0x70);
    ((SslcCert *)cert)->key = (void *)(cert + 0x40);
    ((SslcCert *)cert)->references = 1;
    return cert;
}
