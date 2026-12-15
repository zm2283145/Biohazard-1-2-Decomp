// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_006E4B28.c */
/* netdnas: SSL-C's accessor for a cipher's numeric identifier. Syphon Filter's decomp matched the same bytes under a
   name from its own library; that name does not fit this code. */

#include "ssl/netdnas_sslc.h"

/* likely: EVP_CIPHER_nid (high; same instructions as nethttp's EVP_CIPHER_nid, placed by address order and member
   offset; name held: already a symbol of the game) */
// src: SYPHON src/lib/medius/medius_17.c GetCodecType
int func_006E4B28(EVP_CIPHER *cipher) {
    return cipher->nid;
}
