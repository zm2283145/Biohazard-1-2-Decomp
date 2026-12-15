// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_006E4AF0.c */
/* netdnas: SSL-C's accessors for a digest method's types. Syphon Filter's decomp matched the same bytes under names
   from its own library; those names do not fit this code. */

#include "ssl/netdnas_sslc.h"

/* likely: EVP_MD_type (high; same instructions as nethttp's EVP_MD_type, placed by address order and member offset;
   name held: already a symbol of the game) */
// src: SYPHON src/lib/medius/medius_41.c GetPlayerCountInSet
int func_006E4AF0(EVP_MD *md) {
    return md->type;
}

/* likely: EVP_MD_pkey_type (high; same instructions as nethttp's EVP_MD_pkey_type, placed by address order and member
   offset; name held: already a symbol of the game) */
// src: SYPHON src/lib/medius/medius_41.c GetResourceLimit
int func_006E4AF8(EVP_MD *md) {
    return md->pkey_type;
}
