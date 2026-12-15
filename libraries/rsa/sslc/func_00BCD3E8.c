// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCD3E8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl_cert_free: drops a reference to a certificate set and, with the last, frees its temporary keys, key pairs and
   chain.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD3E8.c. */

#include "nethttp/sslc/mem.h"

extern char D_0071DF38[];

typedef struct stack_st STACK;

typedef struct rsa_st RSA;

extern void RSA_free(RSA *r);

typedef struct dh_st DH;

extern void DH_free(DH *dh);

typedef struct evp_pkey_st EVP_PKEY;

extern void SSLCERT_PKEY_free(EVP_PKEY *pkey);

typedef struct x509_st X509;

extern void SSLCERT_free(X509 *a);

extern int R_locked_add(int *pointer, int amount, int type, char *file, int line);

typedef struct cert_pkey_st {
    X509 *x509;
    EVP_PKEY *privatekey;
} CERT_PKEY;

typedef struct cert_st {
    unsigned char reserved_00[32];
    RSA *rsa_tmp;
    RSA *rsa_tmp2;
    RSA *rsa_tmp3;
    DH *dh_tmp;
    DH *dh_tmp2;
    unsigned char reserved_34[12];
    CERT_PKEY pkeys[5];
    STACK *cert_chain;
    int references;
} CERT;

// src: PES6 src/overlays/https/func_00BCD3E8.c func_00BCD3E8
void ssl_cert_free(CERT *c) {
    int i;
    i = R_locked_add(&c->references, -1, 13, D_0071DF38, 79);
    if (i > 0) {
        return;
    }
    if (c->rsa_tmp) {
        RSA_free(c->rsa_tmp);
    }
    if (c->rsa_tmp2) {
        RSA_free(c->rsa_tmp2);
    }
    if (c->rsa_tmp3) {
        RSA_free(c->rsa_tmp3);
    }
    if (c->dh_tmp) {
        DH_free(c->dh_tmp);
    }
    if (c->dh_tmp2) {
        DH_free(c->dh_tmp2);
    }
    for (i = 0; i < 5; i++) {
        if (c->pkeys[i].x509 != ((void *)0)) {
            SSLCERT_free(c->pkeys[i].x509);
        }
        if (c->pkeys[i].privatekey != ((void *)0)) {
            SSLCERT_PKEY_free(c->pkeys[i].privatekey);
        }
    }

    if (c->cert_chain != ((void *)0)) {
        sk_pop_free(c->cert_chain, SSLCERT_free);
    }
    R_free((char *)c);
}
