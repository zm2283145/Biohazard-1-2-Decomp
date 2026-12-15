// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB5E18.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   i2d_DSAPublicKey: DER encoding of a DSA public key, as a sequence with p, q and g when write_params is set and as
   a bare INTEGER otherwise.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5E18.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

typedef struct bignum_st {
    unsigned char reserved_00[12];
    int neg;
    unsigned char reserved_10[4];
} BIGNUM;

extern int BN_num_bits(BIGNUM *a);

extern int BN_bn2bin(BIGNUM *a, unsigned char *to);

typedef struct dsa_st {
    unsigned char reserved_00[8];
    int write_params;
    BIGNUM *p;
    BIGNUM *q;
    BIGNUM *g;
    BIGNUM *pub_key;
    unsigned char reserved_1c[24];
} DSA;

extern int i2d_ASN1_INTEGER(ASN1_STRING *a, unsigned char **pp);

// src: PES6 src/overlays/https/func_00BB5E18.c func_00BB5E18
int i2d_DSAPublicKey(DSA *a, unsigned char **pp) {
    BIGNUM *num[4];
    ASN1_STRING bs;
    unsigned int j;
    unsigned int i;
    unsigned int tot = 0;
    unsigned int len;
    unsigned int max = 0;
    unsigned int t = 0;
    unsigned int all;
    unsigned int n = 1;
    unsigned char *p;
    if (a == ((void *)0)) {
        return 0;
    }
    all = a->write_params;
    num[0] = a->pub_key;
    if (all) {
        num[1] = a->p;
        num[2] = a->q;
        num[3] = a->g;
        n = 4;
    }
    for (i = 0; i < n; i++) {
        j = BN_num_bits(num[i]);
        len = (j == 0) ? (0) : ((j / 8) + 1);
        if (len > max) {
            max = len;
        }
        len = ASN1_object_size(0, len, (num[i]->neg) ? (2 + 0x100) : (2));
        tot += len;
    }

    if (all) {
        t = ASN1_object_size(1, tot, 16);
        if (pp == ((void *)0)) {
            return t;
        }
    } else {
        if (pp == ((void *)0)) {
            return tot;
        }
    }
    p = *pp;
    if (all) {
        ASN1_put_object(&p, 1, tot, 16, 0x00);
    } else {
        t = tot;
    }
    bs.type = 2;
    bs.data = (unsigned char *)R_malloc(max + 4);
    if (bs.data == ((void *)0)) {
        ERR_put_error(13, 180, 1 | 32, (void *)0, 0);
        return -1;
    }
    for (i = 0; i < n; i++) {
        bs.length = BN_bn2bin(num[i], bs.data);
        i2d_ASN1_INTEGER(&bs, &p);
    }

    R_free((char *)((char *)bs.data));
    *pp = p;
    return t;
}
