// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA0018.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_NAME_ENTRY_new.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA0018.c. */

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

typedef struct asn1_object_st ASN1_OBJECT;

typedef struct asn1_string_st ASN1_STRING;

extern ASN1_STRING *ASN1_STRING_new(void);

typedef struct X509_name_entry_st {
    int reserved00;
    ASN1_OBJECT *object;
    ASN1_STRING *value;
    int set;
    int size;
} X509_NAME_ENTRY;

/* @bug: when ASN1_STRING_new fails, the entry is never freed. */
// src: PES6 src/overlays/https/func_00BA0018.c func_00BA0018
X509_NAME_ENTRY *X509_NAME_ENTRY_new() {
    X509_NAME_ENTRY *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_NAME_ENTRY *)R_malloc(sizeof(X509_NAME_ENTRY))) == ((void *)0)) {
        c.line = 238;
        goto err2;
    }

    ret->reserved00 = 0;
    ret->object = (void *)0;
    ret->set = 0;
    if ((ret->value = ASN1_STRING_new()) == ((void *)0)) {
        return (void *)0;
    }
    return ret;
err2:
    ERR_put_error(13, 211, 1 | 32, (void *)0, 0);

    return (void *)0;
}
