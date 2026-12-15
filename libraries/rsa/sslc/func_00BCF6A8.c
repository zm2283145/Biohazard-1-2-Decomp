// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCF6A8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl_set_cert: stores a certificate in the slot for its key type, dropping a private key that does not match it.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCF6A8.c. */

#include "nethttp/sslc/err.h"

typedef struct rsa_st RSA;

extern int RSA_flags(RSA *r);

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

extern void SSLCERT_PKEY_free(EVP_PKEY *pkey);

extern int SSL_EVP_PKEY_copy_parameters(EVP_PKEY *to, EVP_PKEY *from);

typedef struct x509_st X509;

extern void SSLCERT_free(X509 *a);

extern EVP_PKEY *SSLCERT_get_pubkey(X509 *x);

extern int SSLCERT_check_private_key(X509 *x509, EVP_PKEY *pkey);

extern void ERR_clear_error(void);

typedef struct cert_pkey_st {
    X509 *x509;
    EVP_PKEY *privatekey;
} CERT_PKEY;

typedef struct cert_st {
    unsigned char reserved_00[4];
    CERT_PKEY *key;
    int valid;
    unsigned char reserved_0c[52];
    CERT_PKEY pkeys[5];
    unsigned char reserved_68[8];
} CERT;

extern int ssl_cert_type(X509 *x, EVP_PKEY *pkey);

extern void SSLCERT_reference_inc(X509 *);

// src: PES6 src/overlays/https/func_00BCF6A8.c func_00BCF6A8
int ssl_set_cert(CERT *c, X509 *x) {
    EVP_PKEY *pkey;
    int i;
    int ok = 0;
    int bad = 0;
    pkey = SSLCERT_get_pubkey(x);
    if (pkey == ((void *)0)) {
        ERR_put_error(20, 191, 268, (void *)0, 0);
        return 0;
    }
    i = ssl_cert_type(x, pkey);
    if (i < 0) {
        ERR_put_error(20, 191, 247, (void *)0, 0);
        return 0;
    }
    if (c->pkeys[i].privatekey != ((void *)0)) {
        SSL_EVP_PKEY_copy_parameters(pkey, c->pkeys[i].privatekey);
        ERR_clear_error();
        if ((c->pkeys[i].privatekey->type == 6) && (RSA_flags(c->pkeys[i].privatekey->pkey.rsa) & 0x01)) {
            ok = 1;
        } else {
            if (!SSLCERT_check_private_key(x, c->pkeys[i].privatekey)) {
                if ((i == 3) || (i == 4)) {
                    i = (i == 3) ? (4) : (3);
                    if (c->pkeys[i].privatekey == ((void *)0)) {
                        ok = 1;
                    } else {
                        if (!SSLCERT_check_private_key(x, c->pkeys[i].privatekey)) {
                            bad = 1;
                        } else {
                            ok = 1;
                        }
                    }
                } else {
                    bad = 1;
                }
            } else {
                ok = 1;
            }
        }
    } else {
        ok = 1;
    }
    if (bad) {
        SSLCERT_PKEY_free(c->pkeys[i].privatekey);
        c->pkeys[i].privatekey = (void *)0;
    }
    if (c->pkeys[i].x509 != ((void *)0)) {
        SSLCERT_free(c->pkeys[i].x509);
    }
    SSLCERT_reference_inc(x);
    c->pkeys[i].x509 = x;
    c->key = &c->pkeys[i];
    c->valid = 0;
    return 1;
}
