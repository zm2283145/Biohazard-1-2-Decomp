// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE17B0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   d2i_X509_CRL: decodes a certificate revocation list.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE17B0.c. */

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

typedef struct asn1_string_st ASN1_STRING;

extern ASN1_STRING *d2i_ASN1_BIT_STRING(ASN1_STRING **a, unsigned char **pp, long length);

extern int asn1_Finish(ASN1_CTX *c);

typedef struct X509_algor_st X509_ALGOR;

typedef struct X509_crl_info_st X509_CRL_INFO;

typedef struct X509_crl_st {
    X509_CRL_INFO *crl;
    X509_ALGOR *sig_alg;
    ASN1_STRING *signature;
} X509_CRL;

extern X509_ALGOR *d2i_X509_ALGOR(X509_ALGOR **a, unsigned char **pp, long length);

extern int asn1_GetSequence(ASN1_CTX *c, long *length);

extern void asn1_add_error(unsigned char *address, int offset);

extern X509_CRL_INFO *d2i_X509_CRL_INFO(X509_CRL_INFO **a, unsigned char **pp, long length);

extern X509_CRL *X509_CRL_new();

extern void X509_CRL_free(X509_CRL *a);

// src: PES6 src/overlays/https/func_00BE17B0.c func_00BE17B0
X509_CRL *d2i_X509_CRL(X509_CRL **a, unsigned char **pp, long length) {
    ASN1_CTX c;
    X509_CRL *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_CRL *)X509_CRL_new()) == ((void *)0)) {
            c.line = 188;
            goto err;
        }
    } else {
        ret = *a;
    };
    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);
    ;
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 191;
        goto err;
    };
    c.q = c.p;
    if (d2i_X509_CRL_INFO(&ret->crl, &c.p, c.slen) == ((void *)0)) {
        c.line = 192;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    c.q = c.p;
    if (d2i_X509_ALGOR(&ret->sig_alg, &c.p, c.slen) == ((void *)0)) {
        c.line = 193;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    c.q = c.p;
    if (d2i_ASN1_BIT_STRING(&ret->signature, &c.p, c.slen) == ((void *)0)) {
        c.line = 194;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    if (!asn1_Finish(&c)) {
        c.line = 196;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0)) {
        *a = ret;
    }
    return ret;
    ;
err:
    ERR_put_error(13, 163, c.error, (void *)0, 0);

    asn1_add_error(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        X509_CRL_free(ret);
    }
    return (void *)0;
}
