// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE28F0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   d2i_X509_SIG: decodes a DigestInfo: algorithm and digest.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE28F0.c. */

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

extern ASN1_STRING *d2i_ASN1_OCTET_STRING(ASN1_STRING **a, unsigned char **pp, long l);

extern int asn1_Finish(ASN1_CTX *c);

typedef struct X509_algor_st X509_ALGOR;

typedef struct X509_sig_st {
    X509_ALGOR *algor;
    ASN1_STRING *digest;
} X509_SIG;

extern X509_ALGOR *d2i_X509_ALGOR(X509_ALGOR **a, unsigned char **pp, long length);

extern int asn1_GetSequence(ASN1_CTX *c, long *length);

extern void asn1_add_error(unsigned char *address, int offset);

extern X509_SIG *X509_SIG_new();

extern void X509_SIG_free(X509_SIG *a);

// src: PES6 src/overlays/https/func_00BE28F0.c func_00BE28F0
X509_SIG *d2i_X509_SIG(X509_SIG **a, unsigned char **pp, long length) {
    ASN1_CTX c;
    X509_SIG *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_SIG *)X509_SIG_new()) == ((void *)0)) {
            c.line = 41;
            goto err;
        }
    } else {
        ret = *a;
    };
    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);
    ;
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 44;
        goto err;
    };
    c.q = c.p;
    if (d2i_X509_ALGOR(&ret->algor, &c.p, c.slen) == ((void *)0)) {
        c.line = 45;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    c.q = c.p;
    if (d2i_ASN1_OCTET_STRING(&ret->digest, &c.p, c.slen) == ((void *)0)) {
        c.line = 46;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    if (!asn1_Finish(&c)) {
        c.line = 47;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0)) {
        *a = ret;
    }
    return ret;
    ;
err:
    ERR_put_error(13, 174, c.error, (void *)0, 0);

    asn1_add_error(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        X509_SIG_free(ret);
    }
    return (void *)0;
}
