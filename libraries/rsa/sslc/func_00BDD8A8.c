// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BDD8A8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_STORE_add_crl: adds a revocation list to the store's table.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD8A8.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"


typedef unsigned int size_t;

extern void R_lock_ctrl(int mode, int type, char *file, int line);

typedef struct lhash_st LHASH;

extern char *lh_insert(LHASH *lh, char *data);

extern char *lh_delete(LHASH *lh, char *data);

typedef struct evp_pkey_st EVP_PKEY;

typedef struct x509_st X509;

typedef struct X509_crl_st X509_CRL;

typedef struct x509_object_st {
    int type;
    union {
        char *ptr;
        X509 *x509;
        X509_CRL *crl;
        EVP_PKEY *pkey;
    } data;
} X509_OBJECT;

typedef struct x509_store_st {
    unsigned char reserved_00[4];
    LHASH *certs;
    unsigned char reserved_08[24];
} X509_STORE;

extern void X509_OBJECT_up_ref_count(X509_OBJECT *a);

extern void X509_OBJECT_free_contents(X509_OBJECT *a);

char D_0071F988[48] = "./crypto/x509/../../crypto/x509/x509_st.c";

/* @bug: obj's type and data are never filled in with the revocation list x, so an uninitialised record is referenced
   and inserted into the table. */
// src: PES6 src/overlays/https/func_00BDD8A8.c func_00BDD8A8
int X509_STORE_add_crl(X509_STORE *ctx, X509_CRL *x) {
    X509_OBJECT *obj;
    X509_OBJECT *r;
    int ret = 1;
    if (x == 0) {
        return 0;
    }
    obj = (X509_OBJECT *)R_malloc(sizeof(X509_OBJECT));
    if (obj == 0) {
        ERR_put_error(11, 233, 1 | 32, 0, 0);
        return 0;
    }
    R_lock_ctrl(1 | 8, 11, D_0071F988, 113);
    X509_OBJECT_up_ref_count(obj);
    r = (X509_OBJECT *)lh_insert(ctx->certs, (char *)obj);
    if (r != 0) {
        lh_delete(ctx->certs, (char *)obj);
        X509_OBJECT_free_contents(obj);
        R_free((char *)obj);
        lh_insert(ctx->certs, (char *)r);
        ERR_put_error(11, 233, 155, 0, 0);
        ret = 0;
    }
    R_lock_ctrl(2 | 8, 11, D_0071F988, 128);
    return ret;
}
