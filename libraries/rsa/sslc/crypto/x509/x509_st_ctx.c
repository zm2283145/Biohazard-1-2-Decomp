// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > x509 > x509_st_ctx.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (x509_st_ctx.c).
   X509_STORE_CTX_set_depth and X509_STORE_CTX_set_error. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/lhash/lhash_2.h"
#include "ssl/crypto/x509/x509_2.h"

/* SSL-C: accessor of depth. */
// src: OPENBN ref/sslc-2.1.0/crypto/x509/x509_st_ctx.c X509_STORE_CTX_set_depth
void X509_STORE_CTX_set_depth(ctx, depth) X509_STORE_CTX *ctx;
int depth;
{
    ctx->depth = depth;
    return;
}

// src: OPENBN ref/sslc-2.1.0/crypto/x509/x509_st_ctx.c X509_STORE_CTX_set_error
void X509_STORE_CTX_set_error(ctx, err) X509_STORE_CTX *ctx;
int err;
{
    ctx->error = err;
}
