// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BCF568.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_use_PrivateKey: sets this connection's private key, giving it its own certificate set first if it shares the
   context's.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCF568.c. */

#include "nethttp/sslc/err.h"
#include "http/ssl_lifetime.h"

typedef struct evp_pkey_st CertInput;

extern Cert *ssl_cert_new(void);

extern void ssl_cert_free(Cert *);

extern int ssl_set_pkey(Cert *, CertInput *);

// src: PES6 src/overlays/https/func_00BCF568.c func_00BCF568
int SSL_use_PrivateKey(SSL *ssl, CertInput *pkey) {
    Cert *c;
    if (!pkey) {
        ERR_put_error(20, 202, 35, 0, 0);
        return 0;
    }
    if (!ssl->cert || ssl->cert == ssl->ctx->defaultCert) {
        c = ssl_cert_new();
        if (!c) {
            ERR_put_error(20, 202, 33, 0, 0);
            return 0;
        }
        if (ssl->cert) {
            ssl_cert_free(ssl->cert);
        }
        ssl->cert = c;
    }
    c = ssl->cert;
    return ssl_set_pkey(c, pkey);
}
