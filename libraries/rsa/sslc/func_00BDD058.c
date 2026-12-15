// cc: ee-gcc2.96 -O2 -fno-optimize-sibling-calls
/* BOTH GAMES | libraries > rsa > sslc > func_00BDD058.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_get_signature_type.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD058.c. */

#include "http/m2c.h"

/* a certificate, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ void **sig_alg; /* its first word is the algorithm's object */
} CertSig;

extern s32 OBJ_obj2nid(void *);

extern s32 EVP_PKEY_type(s32);

// src: PES6 src/overlays/https/func_00BDD058.c func_00BDD058
void X509_get_signature_type(void *cert) {
    EVP_PKEY_type(OBJ_obj2nid(*((CertSig *)cert)->sig_alg));
}
