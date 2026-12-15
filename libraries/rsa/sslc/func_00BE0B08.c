// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE0B08.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_CINF_new: allocates a certificate's signed part with its members.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE0B08.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

typedef struct stack_st STACK;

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

typedef struct X509_val_st X509_VAL;

typedef struct X509_pubkey_st X509_PUBKEY;

typedef struct X509_name_st X509_NAME;

typedef struct x509_cinf_st {
    ASN1_STRING *version;
    ASN1_STRING *serialNumber;
    X509_ALGOR *signature;
    X509_NAME *issuer;
    X509_VAL *validity;
    X509_NAME *subject;
    X509_PUBKEY *key;
    ASN1_STRING *issuerUID;
    ASN1_STRING *subjectUID;
    STACK *extensions;
} X509_CINF;

extern X509_ALGOR *X509_ALGOR_new(void);

extern X509_VAL *X509_VAL_new(void);

extern X509_PUBKEY *X509_PUBKEY_new(void);

extern X509_NAME *X509_NAME_new(void);

/* @bug: a failed member allocation returns null without freeing what was already allocated. SSLeay does the same. */
// src: PES6 src/overlays/https/func_00BE0B08.c func_00BE0B08
X509_CINF *X509_CINF_new() {
    X509_CINF *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_CINF *)R_malloc(sizeof(X509_CINF))) == ((void *)0)) {
        c.line = 118;
        goto err2;
    };
    ret->version = (void *)0;
    if ((ret->serialNumber = (ASN1_STRING *)ASN1_STRING_type_new(2)) == ((void *)0)) {
        return (void *)0;
    }
    if ((ret->signature = X509_ALGOR_new()) == ((void *)0)) {
        return (void *)0;
    }
    if ((ret->issuer = X509_NAME_new()) == ((void *)0)) {
        return (void *)0;
    }
    if ((ret->validity = X509_VAL_new()) == ((void *)0)) {
        return (void *)0;
    }
    if ((ret->subject = X509_NAME_new()) == ((void *)0)) {
        return (void *)0;
    }
    if ((ret->key = X509_PUBKEY_new()) == ((void *)0)) {
        return (void *)0;
    }
    ret->issuerUID = (void *)0;
    ret->subjectUID = (void *)0;
    ret->extensions = (void *)0;
    return ret;
err2:
    ERR_put_error(13, 204, 1 | 32, (void *)0, 0);

    return (void *)0;
}
