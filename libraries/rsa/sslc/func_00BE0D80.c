// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE0D80.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   d2i_X509_REVOKED: decodes one revoked-certificate entry: serial number, date and optional extensions.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE0D80.c. */

#include "nethttp/sslc/err.h"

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

extern ASN1_STRING *d2i_ASN1_INTEGER(ASN1_STRING **a, unsigned char **pp, long length);

extern ASN1_STRING *d2i_ASN1_UTCTIME(ASN1_STRING **a, unsigned char **pp, long length);

extern STACK *d2i_ASN1_SET(STACK **a, unsigned char **pp, long length, char *(*func)(), void (*free_func)(), int ex_tag,
                           int ex_class);

extern int asn1_Finish(ASN1_CTX *c);

typedef struct X509_extension_st X509_EXTENSION;

typedef struct X509_revoked_st {
    ASN1_STRING *serialNumber;
    ASN1_STRING *revocationDate;
    STACK *extensions;
    unsigned char reserved_0c[4];
} X509_REVOKED;

extern void X509_EXTENSION_free(X509_EXTENSION *a);

extern X509_EXTENSION *d2i_X509_EXTENSION(X509_EXTENSION **a, unsigned char **pp, long length);

extern int asn1_GetSequence(ASN1_CTX *c, long *length);

extern void asn1_add_error(unsigned char *address, int offset);

extern X509_REVOKED *X509_REVOKED_new();

extern void X509_REVOKED_free(X509_REVOKED *a);

// src: PES6 src/overlays/https/func_00BE0D80.c func_00BE0D80
X509_REVOKED *d2i_X509_REVOKED(X509_REVOKED **a, unsigned char **pp, long length) {
    ASN1_CTX c;
    X509_REVOKED *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_REVOKED *)X509_REVOKED_new()) == ((void *)0)) {
            c.line = 56;
            goto err;
        }
    } else {
        ret = *a;
    };
    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);
    ;
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 59;
        goto err;
    };
    c.q = c.p;
    if (d2i_ASN1_INTEGER(&ret->serialNumber, &c.p, c.slen) == ((void *)0)) {
        c.line = 60;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    c.q = c.p;
    if (d2i_ASN1_UTCTIME(&ret->revocationDate, &c.p, c.slen) == ((void *)0)) {
        c.line = 61;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    if ((c.slen != 0) && ((*c.p) == ((0x00 | 0x20) | 16))) {
        c.q = c.p;
        if (d2i_ASN1_SET(&ret->extensions, &c.p, c.slen, (char *(*)())d2i_X509_EXTENSION,
                         (void (*)())X509_EXTENSION_free, 16, 0x00) == ((void *)0)) {
            c.line = 63;
            goto err;
        }
        c.slen -= c.p - c.q;
        ;
        ;
    };
    if (!asn1_Finish(&c)) {
        c.line = 64;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0)) {
        *a = ret;
    }
    return ret;
    ;
err:
    ERR_put_error(13, 173, c.error, (void *)0, 0);

    asn1_add_error(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        X509_REVOKED_free(ret);
    }
    return (void *)0;
}
