// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCF620.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_CTX_use_certificate: sets the context's default certificate.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCF620.c. */

#include "nethttp/sslc/err.h"

typedef struct x509_st X509;

typedef struct ssl_ctx_st {
    unsigned char reserved_00[160];
    struct cert_st *default_cert;
    unsigned char reserved_a4[28];
} SSL_CTX;

typedef struct cert_st CERT;

extern CERT *ssl_cert_new(void);

extern int ssl_set_cert(CERT *c, X509 *cert);

// src: PES6 src/overlays/https/func_00BCF620.c func_00BCF620
int SSL_CTX_use_certificate(SSL_CTX *ctx, X509 *cert) {
    CERT *c;
    if (cert == ((void *)0)) {
        ERR_put_error(20, 171, 3 | 32, (void *)0, 0);
        return 0;
    }
    if (ctx->default_cert == ((void *)0)) {
        c = ssl_cert_new();
        if (c == ((void *)0)) {
            ERR_put_error(20, 171, 1 | 32, (void *)0, 0);
            return 0;
        }
        ctx->default_cert = c;
    }
    c = ctx->default_cert;
    return ssl_set_cert(c, cert);
}
