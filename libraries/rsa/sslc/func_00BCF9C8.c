// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCF9C8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_CTX_use_PrivateKey: sets the context's default private key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCF9C8.c. */

#include "nethttp/sslc/err.h"

typedef struct evp_pkey_st EVP_PKEY;

typedef struct ssl_ctx_st {
    unsigned char reserved_00[160];
    struct cert_st *default_cert;
    unsigned char reserved_a4[28];
} SSL_CTX;

typedef struct cert_st CERT;

extern CERT *ssl_cert_new(void);

extern int ssl_set_pkey(CERT *c, EVP_PKEY *pkey);

// src: PES6 src/overlays/https/func_00BCF9C8.c func_00BCF9C8
int SSL_CTX_use_PrivateKey(SSL_CTX *ctx, EVP_PKEY *pkey) {
    CERT *c;
    if (pkey == ((void *)0)) {
        ERR_put_error(20, 174, 3 | 32, (void *)0, 0);
        return 0;
    }
    if (ctx->default_cert == ((void *)0)) {
        c = ssl_cert_new();
        if (c == ((void *)0)) {
            ERR_put_error(20, 174, 1 | 32, (void *)0, 0);
            return 0;
        }
        ctx->default_cert = c;
    }
    c = ctx->default_cert;
    return ssl_set_pkey(c, pkey);
}
