// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE1A28.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_CRL_INFO_new.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1A28.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

typedef struct stack_st {
    unsigned char reserved_00[16];
    int (*comp)();
} STACK;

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

typedef struct X509_name_st X509_NAME;

typedef struct X509_revoked_st X509_REVOKED;

typedef struct X509_crl_info_st {
    ASN1_STRING *version;
    X509_ALGOR *sig_alg;
    X509_NAME *issuer;
    ASN1_STRING *lastUpdate;
    ASN1_STRING *nextUpdate;
    STACK *revoked;
    STACK *extensions;
} X509_CRL_INFO;

extern X509_ALGOR *X509_ALGOR_new(void);

extern X509_NAME *X509_NAME_new(void);

extern int X509_REVOKED_cmp(X509_REVOKED **a, X509_REVOKED **b);

/* @bug: when a later allocation fails, what was already allocated, the object too, is never freed. */
// src: PES6 src/overlays/https/func_00BE1A28.c func_00BE1A28
X509_CRL_INFO *X509_CRL_INFO_new() {
    X509_CRL_INFO *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_CRL_INFO *)R_malloc(sizeof(X509_CRL_INFO))) == ((void *)0)) {
        c.line = 218;
        goto err2;
    };
    ret->version = (void *)0;
    if ((ret->sig_alg = X509_ALGOR_new()) == ((void *)0)) {
        return (void *)0;
    }
    if ((ret->issuer = X509_NAME_new()) == ((void *)0)) {
        return (void *)0;
    }
    if ((ret->lastUpdate = (ASN1_STRING *)ASN1_STRING_type_new(23)) == ((void *)0)) {
        return (void *)0;
    }
    ret->nextUpdate = (void *)0;
    if ((ret->revoked = sk_new((void *)0)) == ((void *)0)) {
        return (void *)0;
    }
    if ((ret->extensions = sk_new((void *)0)) == ((void *)0)) {
        return (void *)0;
    }
    ret->revoked->comp = (int (*)())X509_REVOKED_cmp;
    return ret;
err2:
    ERR_put_error(13, 205, 1 | 32, (void *)0, 0);

    return (void *)0;
}
