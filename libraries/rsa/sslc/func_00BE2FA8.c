// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BE2FA8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   d2i_X509: decodes a certificate and records its subject as a printable line.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE2FA8.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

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

typedef struct X509_name_st X509_NAME;

typedef struct x509_cinf_st {
    unsigned char reserved_00[20];
    X509_NAME *subject;
    unsigned char reserved_18[16];
} X509_CINF;

typedef struct x509_st {
    unsigned char reserved_00[4];
    X509_CINF *cert_info;
    X509_ALGOR *sig_alg;
    ASN1_STRING *signature;
    unsigned char reserved_10[8];
    char *name;
} X509;

extern X509_ALGOR *d2i_X509_ALGOR(X509_ALGOR **a, unsigned char **pp, long length);

extern X509_CINF *d2i_X509_CINF(X509_CINF **a, unsigned char **pp, long length);

extern char *X509_NAME_oneline(X509_NAME *a, char *buf, int size);

extern int asn1_GetSequence(ASN1_CTX *c, long *length);

extern void asn1_add_error(unsigned char *address, int offset);

extern X509 *X509_new();

extern void X509_free(X509 *a);

// src: PES6 src/overlays/https/func_00BE2FA8.c func_00BE2FA8
X509 *d2i_X509(X509 **a, unsigned char **pp, long length) {
    ASN1_CTX c;
    X509 *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509 *)X509_new()) == ((void *)0)) {
            c.line = 61;
            goto err;
        }
    } else {
        ret = *a;
    }

    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);

    if (!asn1_GetSequence(&c, &length)) {
        c.line = 64;
        goto err;
    }

    c.q = c.p;
    if (d2i_X509_CINF(&ret->cert_info, &c.p, c.slen) == ((void *)0)) {
        c.line = 65;
        goto err;
    }
    c.slen -= c.p - c.q;

    c.q = c.p;
    if (d2i_X509_ALGOR(&ret->sig_alg, &c.p, c.slen) == ((void *)0)) {
        c.line = 66;
        goto err;
    }
    c.slen -= c.p - c.q;

    c.q = c.p;
    if (d2i_ASN1_BIT_STRING(&ret->signature, &c.p, c.slen) == ((void *)0)) {
        c.line = 67;
        goto err;
    }
    c.slen -= c.p - c.q;

    if (ret->name != ((void *)0)) {
        R_free((char *)ret->name);
    }
    ret->name = X509_NAME_oneline(ret->cert_info->subject, (void *)0, 0);
    if (!asn1_Finish(&c)) {
        c.line = 72;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0)) {
        *a = ret;
    }
    return ret;

err:
    ERR_put_error(13, 159, c.error, (void *)0, 0);

    asn1_add_error(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        X509_free(ret);
    }
    return (void *)0;
}
