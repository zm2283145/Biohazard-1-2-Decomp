// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAE730.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   d2i_PrivateKey: decodes an RSA or DSA private key of the given type into an EVP key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE730.c. */

#include "nethttp/sslc/err.h"

typedef struct rsa_st RSA;

extern RSA *d2i_RSAPrivateKey(RSA **a, unsigned char **pp, long length);

typedef struct dsa_st DSA;

extern DSA *d2i_DSAPrivateKey(DSA **a, unsigned char **pp, long length);

typedef struct evp_pkey_st {
    int type;
    int save_type;
    unsigned char reserved_08[4];
    union {
        char *ptr;
        struct rsa_st *rsa;
        struct dsa_st *dsa;
        struct dh_st *dh;
    } pkey;
    unsigned char reserved_10[8];
} EVP_PKEY;

extern int EVP_PKEY_type(int type);

extern EVP_PKEY *EVP_PKEY_new(void);

extern void EVP_PKEY_free(EVP_PKEY *pkey);

// src: PES6 src/overlays/https/func_00BAE730.c func_00BAE730
EVP_PKEY *d2i_PrivateKey(int type, EVP_PKEY **a, unsigned char **pp, long length) {
    EVP_PKEY *ret;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = EVP_PKEY_new()) == ((void *)0)) {
            ERR_put_error(13, 155, 2054, (void *)0, 0);
            return (void *)0;
        }
    } else {
        ret = *a;
    }
    ret->save_type = type;
    ret->type = EVP_PKEY_type(type);
    switch (ret->type) {
    case 6:
        if ((ret->pkey.rsa = d2i_RSAPrivateKey((void *)0, pp, length)) == ((void *)0)) {
            ERR_put_error(13, 155, 2061, (void *)0, 0);
            goto err;
        }
        break;

    case 116:
        if ((ret->pkey.dsa = d2i_DSAPrivateKey((void *)0, pp, length)) == ((void *)0)) {
            ERR_put_error(13, 155, 2061, (void *)0, 0);
            goto err;
        }
        break;

    default:
        ERR_put_error(13, 155, 143, (void *)0, 0);
        goto err;
    }

    if (a != ((void *)0)) {
        *a = ret;
    }
    return ret;
err:
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        EVP_PKEY_free(ret);
    }

    return (void *)0;
}
