// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BC9B70.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl_rsa_public_encrypt: encrypts with the RSA public key of the peer certificate.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC9B70.c. */

#include "nethttp/sslc/err.h"

typedef struct rsa_st RSA;

extern int RSA_public_encrypt(int flen, unsigned char *from, unsigned char *to, RSA *rsa, int padding);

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

typedef struct x509_st X509;

extern EVP_PKEY *SSLCERT_get_pubkey(X509 *x);

typedef struct cert_pkey_st {
    X509 *x509;
    unsigned char reserved_04[4];
} CERT_PKEY;

typedef struct cert_st {
    unsigned char reserved_00[4];
    CERT_PKEY *key;
    unsigned char reserved_08[88];
} CERT;

// src: PES6 src/overlays/https/func_00BC9B70.c func_00BC9B70
int ssl_rsa_public_encrypt(CERT *c, int len, unsigned char *from, unsigned char *to, int padding) {
    EVP_PKEY *pkey = (void *)0;
    int i = -1;
    if (((c == ((void *)0)) || (c->key->x509 == ((void *)0))) ||
        ((pkey = SSLCERT_get_pubkey(c->key->x509)) == ((void *)0))) {
        ERR_put_error(20, 188, 192, (void *)0, 0);
        return -1;
    }
    if (pkey->type != 6) {
        ERR_put_error(20, 188, 209, (void *)0, 0);
        goto end;
    }
    i = RSA_public_encrypt(len, from, to, pkey->pkey.rsa, padding);
    if (i < 0) {
        ERR_put_error(20, 188, 2052, (void *)0, 0);
    }
end:
    return i;
}
