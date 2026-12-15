// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > evp > evp_md_init.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (evp_md_init.c).
   EVP_MD_CTX_init: sizes and clears a digest context's state. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "nethttp/sslc-2.1.0/crypto/evp/evp.h"

// src: OPENBN ref/sslc-2.1.0/crypto/evp/evp_md_init.c EVP_MD_CTX_init
#line 11

int EVP_MD_CTX_init(ctx)
EVP_MD_CTX *ctx;
{
    ctx->flags = 0;
    if (ctx->digest != NULL) {
        if (ctx->md_data_size != ctx->digest->ctx_size) {
            if (ctx->md_data != NULL) {
                memset(ctx->md_data, 0, ctx->md_data_size);
                R_free(ctx->md_data);
            }
            ctx->md_data = (char *)R_malloc(ctx->digest->ctx_size);
            if (ctx->md_data == NULL) {
#line 71 /* the line number is part of the binary */
                EVPerr(EVP_F_EVP_MD_CTX_INIT, ERR_R_MALLOC_FAILURE);
                return (0);
            }
            ctx->md_data_size = ctx->digest->ctx_size;
        }
    }
    if (ctx->md_data != NULL) {
        memset(ctx->md_data, 0, ctx->md_data_size);
    }
    return (1);
}
