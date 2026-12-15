// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE2C38.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   d2i_X509_VAL: decodes a validity period.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE2C38.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/asn1.h"

extern ASN1_STRING *d2i_ASN1_UTCTIME(ASN1_STRING **a, unsigned char **pp, long length);

typedef struct X509_val_st {
    ASN1_STRING *notBefore;
    ASN1_STRING *notAfter;
} X509_VAL;

extern X509_VAL *X509_VAL_new();

extern void X509_VAL_free(X509_VAL *a);

// src: PES6 src/overlays/https/func_00BE2C38.c func_00BE2C38
X509_VAL *d2i_X509_VAL(X509_VAL **a, unsigned char **pp, long length) {
    ASN1_CTX c;
    X509_VAL *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_VAL *)X509_VAL_new()) == ((void *)0)) {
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
    if (d2i_ASN1_UTCTIME(&ret->notBefore, &c.p, c.slen) == ((void *)0)) {
        c.line = 45;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    c.q = c.p;
    if (d2i_ASN1_UTCTIME(&ret->notAfter, &c.p, c.slen) == ((void *)0)) {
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
    ERR_put_error(13, 175, c.error, (void *)0, 0);

    asn1_add_error(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        X509_VAL_free(ret);
    }
    return (void *)0;
}
