// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BAED68.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   d2i_DSAPublicKey: decodes a DSA public key, either a bare INTEGER or the sequence public key, p, q, g
   (write_params then 1).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAED68.c. */

#include "nethttp/sslc/err.h"

typedef struct bignum_st BIGNUM;

extern BIGNUM *BN_bin2bn(unsigned char *s, int len, BIGNUM *ret);

typedef struct dsa_st {
    unsigned char reserved_00[8];
    int write_params;
    BIGNUM *p;
    BIGNUM *q;
    BIGNUM *g;
    BIGNUM *pub_key;
    unsigned char reserved_1c[24];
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

/* @bug: in the sequence form the public key is decoded into ret->p's number, not ret->pub_key's; decoding into a key
   that already has p leaves both members pointing at one number holding p. */
// src: PES6 src/overlays/https/func_00BAED68.c func_00BAED68
DSA *d2i_DSAPublicKey(DSA **a, unsigned char **pp, long length) {
    int i = 130;
    ASN1_STRING *bs = (void *)0;
    ASN1_CTX c;
    DSA *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (DSA *)DSA_new()) == ((void *)0)) {
            c.line = 36;
            goto err;
        }
    } else {
        ret = *a;
    }

    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);

    if ((length != 0) && (((*c.p) & (~0x20)) == (0x00 | 2))) {
        c.slen = length;
        c.q = c.p;
        if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == ((void *)0)) {
            c.line = 43;
            goto err;
        }
        c.slen -= c.p - c.q;

        if ((ret->pub_key = BN_bin2bn(bs->data, bs->length, ret->pub_key)) == ((void *)0)) {
            goto err_bn;
        }
        ret->write_params = 0;
    } else {
        if (!asn1_GetSequence(&c, &length)) {
            c.line = 50;
            goto err;
        }

        c.q = c.p;
        if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == ((void *)0)) {
            c.line = 51;
            goto err;
        }
        c.slen -= c.p - c.q;

        if ((ret->pub_key = BN_bin2bn(bs->data, bs->length, ret->p)) == ((void *)0)) {
            goto err_bn;
        }
        c.q = c.p;
        if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == ((void *)0)) {
            c.line = 56;
            goto err;
        }
        c.slen -= c.p - c.q;

        if ((ret->p = BN_bin2bn(bs->data, bs->length, ret->p)) == ((void *)0)) {
            goto err_bn;
        }
        c.q = c.p;
        if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == ((void *)0)) {
            c.line = 59;
            goto err;
        }
        c.slen -= c.p - c.q;

        if ((ret->q = BN_bin2bn(bs->data, bs->length, ret->q)) == ((void *)0)) {
            goto err_bn;
        }
        c.q = c.p;
        if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == ((void *)0)) {
            c.line = 62;
            goto err;
        }
        c.slen -= c.p - c.q;

        if ((ret->g = BN_bin2bn(bs->data, bs->length, ret->g)) == ((void *)0)) {
            goto err_bn;
        }
        ret->write_params = 1;
    }
    ASN1_STRING_free((ASN1_STRING *)bs);
    bs = (void *)0;
    if (!asn1_Finish(&c)) {
        c.line = 70;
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
    ERR_put_error(13, 139, i, (void *)0, 0);

    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        DSA_free(ret);
    }
    if (bs != ((void *)0)) {
        ASN1_STRING_free((ASN1_STRING *)bs);
    }
    return (void *)0;
}
