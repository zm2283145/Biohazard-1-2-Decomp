// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BAE4B8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   d2i_DSAparams: decodes the DER sequence p, q, g into a DSA key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE4B8.c. */

#include "nethttp/sslc/err.h"

typedef struct bignum_st BIGNUM;

extern BIGNUM *BN_bin2bn(unsigned char *s, int len, BIGNUM *ret);

typedef struct dsa_st {
    unsigned char reserved_00[12];
    BIGNUM *p;
    BIGNUM *q;
    BIGNUM *g;
    unsigned char reserved_18[28];
} DSA;

extern DSA *DSA_new(void);

extern void DSA_free(DSA *r);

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

typedef struct asn1_string_st {
    int length;
    unsigned char reserved_04[4];
    unsigned char *data;
    unsigned char reserved_0c[12];
} ASN1_STRING;

extern void ASN1_STRING_free(ASN1_STRING *a);

extern ASN1_STRING *d2i_ASN1_INTEGER(ASN1_STRING **a, unsigned char **pp, long length);

extern int asn1_Finish(ASN1_CTX *c);

extern int asn1_GetSequence(ASN1_CTX *c, long *length);

/* @bug: bs is freed before asn1_Finish; when that fails, the error path frees it a second time. SSLeay does the
   same. */
// src: PES6 src/overlays/https/func_00BAE4B8.c func_00BAE4B8
DSA *d2i_DSAparams(DSA **a, unsigned char **pp, long length) {
    int i = 4;
    ASN1_STRING *bs = (void *)0;
    ASN1_CTX c;
    DSA *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (DSA *)DSA_new()) == ((void *)0)) {
            c.line = 37;
            goto err;
        }
    } else {
        ret = *a;
    }

    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);

    if (!asn1_GetSequence(&c, &length)) {
        c.line = 40;
        goto err;
    }

    c.q = c.p;
    if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == ((void *)0)) {
        c.line = 41;
        goto err;
    }
    c.slen -= c.p - c.q;

    if ((ret->p = BN_bin2bn(bs->data, bs->length, ret->p)) == ((void *)0)) {
        goto err_bn;
    }
    c.q = c.p;
    if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == ((void *)0)) {
        c.line = 43;
        goto err;
    }
    c.slen -= c.p - c.q;

    if ((ret->q = BN_bin2bn(bs->data, bs->length, ret->q)) == ((void *)0)) {
        goto err_bn;
    }
    c.q = c.p;
    if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == ((void *)0)) {
        c.line = 45;
        goto err;
    }
    c.slen -= c.p - c.q;

    if ((ret->g = BN_bin2bn(bs->data, bs->length, ret->g)) == ((void *)0)) {
        goto err_bn;
    }
    ASN1_STRING_free((ASN1_STRING *)bs);
    if (!asn1_Finish(&c)) {
        c.line = 50;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0)) {
        *a = ret;
    }
    return ret;

err_bn:
    i = 0x803;

err:
    ERR_put_error(13, 137, i, (void *)0, 0);

    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        DSA_free(ret);
    }
    if (bs != ((void *)0)) {
        ASN1_STRING_free((ASN1_STRING *)bs);
    }
    return (void *)0;
}
