// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE0280_1.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_SIG_free: frees a DigestInfo: its algorithm and digest.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE0280.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

typedef struct X509_sig_st {
    X509_ALGOR *algor;
    ASN1_STRING *digest;
} X509_SIG;

extern void ASN1_STRING_free(ASN1_STRING *a);

extern void X509_ALGOR_free(X509_ALGOR *a);

// src: PES6 src/overlays/https/func_00BE0280.c func_00BE0280
void X509_SIG_free(X509_SIG *a) {
    if (a == 0) {
        return;
    }
    X509_ALGOR_free(a->algor);
    ASN1_STRING_free(a->digest);
    R_free((char *)((char *)a));
}
