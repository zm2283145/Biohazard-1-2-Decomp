// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BBA358.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_PKEY_copy_parameters: copies the DSA parameters p, q and g from one key to another of the same type.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA358.c. */

#include "nethttp/sslc/err.h"

typedef struct bignum_st BIGNUM;

extern void BN_free(BIGNUM *a);

extern BIGNUM *BN_dup(BIGNUM *a);

typedef struct dsa_st {
    unsigned char reserved_00[12];
    BIGNUM *p;
    BIGNUM *q;
    BIGNUM *g;
    unsigned char reserved_18[28];
} DSA;

typedef struct evp_pkey_st {
    int type;
    unsigned char reserved_04[8];
    union {
        char *ptr;
        struct rsa_st *rsa;
        struct dsa_st *dsa;
        struct dh_st *dh;
    } pkey;
    unsigned char reserved_10[8];
} EVP_PKEY;

extern int EVP_PKEY_missing_parameters(EVP_PKEY *pkey);

// src: PES6 src/overlays/https/func_00BBA358.c func_00BBA358
int EVP_PKEY_copy_parameters(EVP_PKEY *to, EVP_PKEY *from) {
    if (to->type != from->type) {
        ERR_put_error(6, 104, 102, (void *)0, 0);
        goto err;
    }
    if (EVP_PKEY_missing_parameters(from)) {
        ERR_put_error(6, 104, 115, (void *)0, 0);
        goto err;
    }
    if (to->type == 116) {
        BIGNUM *a;
        if ((a = BN_dup(from->pkey.dsa->p)) == ((void *)0)) {
            goto err;
        }
        if (to->pkey.dsa->p != ((void *)0)) {
            BN_free(to->pkey.dsa->p);
        }
        to->pkey.dsa->p = a;
        if ((a = BN_dup(from->pkey.dsa->q)) == ((void *)0)) {
            goto err;
        }
        if (to->pkey.dsa->q != ((void *)0)) {
            BN_free(to->pkey.dsa->q);
        }
        to->pkey.dsa->q = a;
        if ((a = BN_dup(from->pkey.dsa->g)) == ((void *)0)) {
            goto err;
        }
        if (to->pkey.dsa->g != ((void *)0)) {
            BN_free(to->pkey.dsa->g);
        }
        to->pkey.dsa->g = a;
    }
    return 1;
err:
    return 0;
}
