// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BCF310.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_use_certificate: sets this connection's certificate, giving it its own certificate set first if it shares the
   context's.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCF310.c. */

#include "nethttp/sslc/err.h"
#include "http/ssl_lifetime.h"

typedef struct x509_st CertInput;

extern Cert *ssl_cert_new(void);

extern void ssl_cert_free(Cert *);

extern int ssl_set_cert(Cert *, CertInput *);

// src: PES6 src/overlays/https/func_00BCF310.c func_00BCF310
int SSL_use_certificate(SSL *ssl, CertInput *x) {
    Cert *c;
    if (!x) {
        ERR_put_error(20, 199, 35, 0, 0);
        return 0;
    }
    if (!ssl->cert || ssl->cert == ssl->ctx->defaultCert) {
        c = ssl_cert_new();
        if (!c) {
            ERR_put_error(20, 199, 33, 0, 0);
            return 0;
        }
        if (ssl->cert) {
            ssl_cert_free(ssl->cert);
        }
        ssl->cert = c;
    }
    c = ssl->cert;
    return ssl_set_cert(c, x);
}
