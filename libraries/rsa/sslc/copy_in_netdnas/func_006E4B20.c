// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_006E4B20.c */
/* netdnas: SSL-C's accessor for a digest context's method. Syphon Filter's decomp matched the same bytes under a
   name from its own library; that name does not fit this code. */

#include "ssl/netdnas_sslc.h"

/* likely: EVP_MD_CTX_digest (high; same instructions as nethttp's EVP_MD_CTX_digest, placed by address order and
   member offset; name held: already a symbol of the game) */
// src: SYPHON src/lib/medius/medius_41.c GetPlayerCountInSet
EVP_MD *func_006E4B20(EVP_MD_CTX *ctx) {
    return ctx->digest;
}
