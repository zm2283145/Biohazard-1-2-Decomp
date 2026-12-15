// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCFA50.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_CTX_use_PrivateKey_file: loads a PEM private key from a file into the context.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCFA50.c. */

#include "nethttp/sslc/err.h"

typedef struct bio_method_st BIO_METHOD;

typedef struct bio_st BIO;

extern BIO_METHOD *BIO_s_file(void);

extern BIO *BIO_new(BIO_METHOD *type);

extern int BIO_free(BIO *a);

extern long BIO_ctrl(BIO *bp, int cmd, long larg, char *parg);

typedef struct evp_pkey_st EVP_PKEY;

extern void SSLCERT_PKEY_free(EVP_PKEY *pkey);

typedef int pem_password_cb(char *buf, int size, int rwflag);

extern EVP_PKEY *PEM_read_bio_PrivateKey(BIO *bp, EVP_PKEY **x, pem_password_cb *);

typedef struct ssl_ctx_st SSL_CTX;

extern struct ssl_ctx_st {
    unsigned char reserved_00[216];
    pem_password_cb *default_passwd_callback;
    unsigned char reserved_dc[44];
};

extern int SSL_CTX_use_PrivateKey(SSL_CTX *ctx, EVP_PKEY *pkey);

// src: PES6 src/overlays/https/func_00BCFA50.c func_00BCFA50
int SSL_CTX_use_PrivateKey_file(SSL_CTX *ctx, const char *file, int type) {
    int j;
    int ret = 0;
    BIO *in;
    EVP_PKEY *pkey = 0;
    in = BIO_new(BIO_s_file());
    if (in == 0) {
        ERR_put_error(20, 176, 2055, 0, 0);
        goto end;
    }
    if (BIO_ctrl(in, 108, 0x01 | 0x02, (char *)file) <= 0) {
        ERR_put_error(20, 176, 2050, 0, 0);
        goto end;
    }
    if (type == 1) {
        j = 0x809;
        pkey = PEM_read_bio_PrivateKey(in, 0, ctx->default_passwd_callback);
    } else {
        ERR_put_error(20, 176, 124, 0, 0);
        goto end;
    }
    if (pkey == 0) {
        ERR_put_error(20, 176, j, 0, 0);
        goto end;
    }
    ret = SSL_CTX_use_PrivateKey(ctx, pkey);
    SSLCERT_PKEY_free(pkey);
end:
    if (in != 0) {
        BIO_free(in);
    }

    return ret;
}
