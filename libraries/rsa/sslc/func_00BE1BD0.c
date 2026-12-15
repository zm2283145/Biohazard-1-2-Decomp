// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE1BD0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_CRL_INFO_free: frees a revocation list's signed part.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1BD0.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

extern void ASN1_STRING_free(ASN1_STRING *a);

typedef struct X509_name_st {
    STACK *entries;
    int modified;
    BUF_MEM *bytes;
    unsigned long hash;
} X509_NAME;

typedef struct X509_crl_info_st {
    ASN1_STRING *version;
    X509_ALGOR *sig_alg;
    X509_NAME *issuer;
    ASN1_STRING *lastUpdate;
    ASN1_STRING *nextUpdate;
    STACK *revoked;
    STACK *extensions;
} X509_CRL_INFO;

extern void X509_ALGOR_free(X509_ALGOR *a);

extern void X509_EXTENSION_free(X509_EXTENSION *a);

extern void X509_NAME_free(X509_NAME *a);

extern void X509_REVOKED_free(X509_REVOKED *a);

// src: PES6 src/overlays/https/func_00BE1BD0.c func_00BE1BD0
void X509_CRL_INFO_free(X509_CRL_INFO *a) {
    if (a == 0) {
        return;
    }
    ASN1_STRING_free((ASN1_STRING *)a->version);
    X509_ALGOR_free(a->sig_alg);
    X509_NAME_free(a->issuer);
    ASN1_STRING_free((ASN1_STRING *)a->lastUpdate);
    if (a->nextUpdate) {
        ASN1_STRING_free((ASN1_STRING *)a->nextUpdate);
    }
    sk_pop_free(a->revoked, X509_REVOKED_free);
    sk_pop_free(a->extensions, X509_EXTENSION_free);
    R_free((char *)((char *)a));
}
