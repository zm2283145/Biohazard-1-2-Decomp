// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE1AE8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_CRL_new: allocates a revocation list with one reference.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1AE8.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

typedef struct asn1_ctx_st {
    unsigned char *p;
    int eos;
    int error;
    int inf;
    int tag;
    int xclass;
    long slen;
    unsigned char *max;
    unsigned char *q;
    unsigned char **pp;
    int line;
} ASN1_CTX;

typedef struct asn1_string_st ASN1_STRING;

extern ASN1_STRING *ASN1_STRING_type_new(int type);

typedef struct X509_algor_st X509_ALGOR;

typedef struct X509_crl_info_st X509_CRL_INFO;

typedef struct X509_crl_st {
    X509_CRL_INFO *crl;
    X509_ALGOR *sig_alg;
    ASN1_STRING *signature;
    int references;
} X509_CRL;

extern X509_ALGOR *X509_ALGOR_new(void);

extern X509_CRL_INFO *X509_CRL_INFO_new();

// src: PES6 src/overlays/https/func_00BE1AE8.c func_00BE1AE8
X509_CRL *X509_CRL_new() {
    X509_CRL *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_CRL *)R_malloc(sizeof(X509_CRL))) == ((void *)0)) {
        c.line = 236;
        goto err2;
    };
    ret->references = 1;
    if ((ret->crl = X509_CRL_INFO_new()) == ((void *)0)) {
        return (void *)0;
    }
    if ((ret->sig_alg = X509_ALGOR_new()) == ((void *)0)) {
        return (void *)0;
    }
    if ((ret->signature = (ASN1_STRING *)ASN1_STRING_type_new(3)) == ((void *)0)) {
        return (void *)0;
    }
    return ret;
err2:
    ERR_put_error(13, 206, 1 | 32, (void *)0, 0);

    return (void *)0;
}
