// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE0020.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   d2i_X509_ALGOR: decodes an algorithm identifier, with or without a parameter.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE0020.c. */

#include "nethttp/sslc/err.h"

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

typedef struct asn1_type_st ASN1_TYPE;

extern void ASN1_TYPE_free(ASN1_TYPE *a);

extern ASN1_TYPE *d2i_ASN1_TYPE(ASN1_TYPE **a, unsigned char **pp, long length);

extern ASN1_OBJECT *d2i_ASN1_OBJECT(ASN1_OBJECT **a, unsigned char **pp, long length);

extern int asn1_Finish(ASN1_CTX *c);

extern int ASN1_check_infinite_end(unsigned char **p, long len);

typedef struct X509_algor_st {
    ASN1_OBJECT *algorithm;
    ASN1_TYPE *parameter;
} X509_ALGOR;

extern int asn1_GetSequence(ASN1_CTX *c, long *length);

extern void asn1_add_error(unsigned char *address, int offset);

extern X509_ALGOR *X509_ALGOR_new();

extern void X509_ALGOR_free(X509_ALGOR *a);

// src: PES6 src/overlays/https/func_00BE0020.c func_00BE0020
X509_ALGOR *d2i_X509_ALGOR(X509_ALGOR **a, unsigned char **pp, long length) {
    ASN1_CTX c;
    X509_ALGOR *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_ALGOR *)X509_ALGOR_new()) == ((void *)0)) {
            c.line = 44;
            goto err;
        }
    } else {
        ret = *a;
    };
    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);
    ;
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 47;
        goto err;
    };
    c.q = c.p;
    if (d2i_ASN1_OBJECT(&ret->algorithm, &c.p, c.slen) == ((void *)0)) {
        c.line = 48;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    if (!(((c.inf & 1) == 0) ? (c.slen <= 0) : (c.eos = ASN1_check_infinite_end(&c.p, c.slen)))) {
        c.q = c.p;
        if (d2i_ASN1_TYPE(&ret->parameter, &c.p, c.slen) == ((void *)0)) {
            c.line = 50;
            goto err;
        }
        c.slen -= c.p - c.q;
        ;
    } else {
        ASN1_TYPE_free(ret->parameter);
        ret->parameter = (void *)0;
    }
    if (!asn1_Finish(&c)) {
        c.line = 56;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0)) {
        *a = ret;
    }
    return ret;
    ;
err:
    ERR_put_error(13, 160, c.error, (void *)0, 0);

    asn1_add_error(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        X509_ALGOR_free(ret);
    }
    return (void *)0;
}
