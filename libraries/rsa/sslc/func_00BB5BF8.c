// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB5BF8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   i2d_DSAparams: DER encoding of p, q and g; returns the length, and writes only when pp is given.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5BF8.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

typedef struct bignum_st {
    unsigned long *d;
    int top;
    int max;
    int neg;
    int flags;
} BIGNUM;

extern int BN_num_bits(BIGNUM *a);

extern int BN_bn2bin(BIGNUM *a, unsigned char *to);

extern int i2d_ASN1_INTEGER(ASN1_STRING *a, unsigned char **pp);

typedef struct dsa_st {
    int pad;
    int version;
    int write_params;
    BIGNUM *p;
    BIGNUM *q;
    BIGNUM *g;
    BIGNUM *pub_key;
    BIGNUM *priv_key;
    BIGNUM *kinv;
    BIGNUM *r;
    int flags;
    char *method_mont_p;
    int references;
} DSA;

// src: PES6 src/overlays/https/func_00BB5BF8.c func_00BB5BF8
int i2d_DSAparams(DSA *a, unsigned char **pp) {
    BIGNUM *num[3];
    ASN1_STRING bs;
    unsigned int j;
    unsigned int i;
    unsigned int tot = 0;
    unsigned int len;
    unsigned int max = 0;
    int t;
    int ret = -1;
    unsigned char *p;
    if (a == ((void *)0)) {
        return 0;
    }
    num[0] = a->p;
    num[1] = a->q;
    num[2] = a->g;
    for (i = 0; i < 3; i++) {
        if (num[i] == ((void *)0)) {
            continue;
        }
        j = BN_num_bits(num[i]);
        len = (j == 0) ? (0) : ((j / 8) + 1);
        if (len > max) {
            max = len;
        }
        len = ASN1_object_size(0, len, (num[i]->neg) ? (2 + 0x100) : (2));
        tot += len;
    }

    t = ASN1_object_size(1, tot, 16);
    if (pp == ((void *)0)) {
        return t;
    }
    p = *pp;
    ASN1_put_object(&p, 1, tot, 16, 0x00);
    bs.type = 2;
    bs.data = (unsigned char *)R_malloc(max + 4);
    if (bs.data == ((void *)0)) {
        ERR_put_error(13, 178, 1 | 32, (void *)0, 0);
        goto err;
    }
    for (i = 0; i < 3; i++) {
        if (num[i] == ((void *)0)) {
            continue;
        }
        bs.length = BN_bn2bin(num[i], bs.data);
        i2d_ASN1_INTEGER(&bs, &p);
    }

    R_free((char *)((char *)bs.data));
    ret = t;
err:
    *pp = p;

    return ret;
}
