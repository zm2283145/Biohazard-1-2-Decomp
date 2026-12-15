// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BE1E10.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   d2i_X509_EXTENSION: decodes an extension; a critical flag written as false is remembered so it is encoded again.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1E10.c. */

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

typedef struct asn1_string_st ASN1_STRING;

extern ASN1_OBJECT *d2i_ASN1_OBJECT(ASN1_OBJECT **a, unsigned char **pp, long length);

extern int d2i_ASN1_BOOLEAN(int *a, unsigned char **pp, long length);

extern ASN1_STRING *d2i_ASN1_OCTET_STRING(ASN1_STRING **a, unsigned char **pp, long length);

extern int asn1_Finish(ASN1_CTX *c);

typedef struct X509_extension_st {
    ASN1_OBJECT *object;
    short critical;
    short netscape_hack;
    ASN1_STRING *value;
    unsigned char reserved_0c[4];
    long argl;
    char *argp;
    void (*ex_free)();
} X509_EXTENSION;

extern int asn1_GetSequence(ASN1_CTX *c, long *length);

extern void asn1_add_error(unsigned char *address, int offset);

extern X509_EXTENSION *X509_EXTENSION_new();

extern void X509_EXTENSION_free(X509_EXTENSION *a);

// src: PES6 src/overlays/https/func_00BE1E10.c func_00BE1E10
X509_EXTENSION *d2i_X509_EXTENSION(X509_EXTENSION **a, unsigned char **pp, long length) {
    int i;
    ASN1_CTX c;
    X509_EXTENSION *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_EXTENSION *)X509_EXTENSION_new()) == ((void *)0)) {
            c.line = 56;
            goto err;
        }
    } else {
        ret = *a;
    }

    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);

    if (!asn1_GetSequence(&c, &length)) {
        c.line = 59;
        goto err;
    }

    c.q = c.p;
    if (d2i_ASN1_OBJECT(&ret->object, &c.p, c.slen) == ((void *)0)) {
        c.line = 60;
        goto err;
    }
    c.slen -= c.p - c.q;

    if ((ret->argp != ((void *)0)) && (ret->ex_free != ((void *)0))) {
        ret->ex_free(ret);
    }
    ret->argl = 0;
    ret->argp = (void *)0;
    ret->netscape_hack = 0;
    if ((c.slen != 0) && ((*c.p) == (0x00 | 1))) {
        c.q = c.p;
        if (d2i_ASN1_BOOLEAN(&i, &c.p, c.slen) < 0) {
            goto err;
        }
        ret->critical = i;
        c.slen -= c.p - c.q;
        if (ret->critical == 0) {
            ret->netscape_hack = 1;
        }
    }
    c.q = c.p;
    if (d2i_ASN1_OCTET_STRING(&ret->value, &c.p, c.slen) == ((void *)0)) {
        c.line = 76;
        goto err;
    }
    c.slen -= c.p - c.q;

    if (!asn1_Finish(&c)) {
        c.line = 78;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0)) {
        *a = ret;
    }
    return ret;

err:
    ERR_put_error(13, 165, c.error, (void *)0, 0);

    asn1_add_error(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        X509_EXTENSION_free(ret);
    }
    return (void *)0;
}
