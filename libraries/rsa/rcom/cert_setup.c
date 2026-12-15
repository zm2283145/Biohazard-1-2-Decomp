// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > cert_setup.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (cert_setup.c).
   The default certificate provider's chain verification, which builds a store context on the stack, and the verify
   callback setter. */

#include <stdio.h>
#include "ssl/crypto/asn1/asn1_2.h"
#include "ssl/crypto/buffer/buffer.h"
#include "ssl/crypto/x509/x509_2.h"
#include "ssl/crypto/pem/pem_2.h"
#include "ssl/ssl/ssl_locl_2.h"
#include "rcom/sslcert_2.h"

/* Case 30, the verification of a chain: builds an X509_STORE_CTX on the stack with the depth and the
 * SSL, then calls the application callback if any, X509_verify_cert otherwise; *perr gets
 * ctx->error. */
// src: OPENBN ref/rcom-1.1.0/cert_setup.c sslcert_do_verify_cb_helper
int sslcert_do_verify_cb(s, sk, store, cb, cbArg, perr)
SSL *s;
STACK *sk;
X509_STORE *store;
int (*cb)();
void *cbArg;
long *perr;
{
    X509_STORE_CTX ctx;
    X509 *cert;
    int ret;

    ret = 0;
    cert = (X509 *)sk->data[0];
    X509_STORE_CTX_init(&ctx, store, cert, sk);
    if (SSL_get_verify_depth(s) >= 0) {
        X509_STORE_CTX_set_depth(&ctx, SSL_get_verify_depth(s));
    }
    X509_STORE_CTX_set_ex_data(&ctx, SSL_get_ex_data_X509_STORE_CTX_idx(), (char *)s);
    if (cb != 0) {
        ret = (*cb)(&ctx, cbArg);
    } else {
        ret = X509_verify_cert(&ctx, cbArg);
    }
    if (perr != 0) {
        *perr = ctx.error;
    }
    X509_STORE_CTX_cleanup(&ctx);
    return ret;
}

/* Case 39: stores the callback in the verify slot of the X509_STORE and returns 1. */
// src: OPENBN ref/rcom-1.1.0/cert_setup.c sslcert_store_set_verify_cb_helper
int sslcert_store_set_verify_cb(store, cb)
X509_STORE *store;
int (*cb)();
{
    store->verify_cb = cb;
    return 1;
}
