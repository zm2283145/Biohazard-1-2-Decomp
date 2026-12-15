// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BC6BC8_1.c */
/* netdnas: encrypts a block with an RSA private key; returns the output length, or 0. */

#include "ssl/netdnas_sslc.h"

extern SslcPkCtx *func_006F7038(SslcRsa *rsa); /* rsa_get_pk_ctx */
extern SslcPkCrypt func_006EDDB8; /* PK_priv_enc */

/* likely: RSA_private_encrypt (high; byte-identical siblings in nethttp, told apart by their order and spacing,
   which are the same here; name held: already a symbol of the game) */
// src: PES6 src/overlays/https/func_00BC6BC8.c func_00BC6BC8
s32 func_006F6C18(s32 length, u8 *input, u8 *output, SslcRsa *rsa, s32 padding) {
    s32 result = 0;
    u32 written;
    SslcPkCtx *key;
    void *options = padding == SSLC_RSA_SSLV23_PADDING ? (void *)SSLC_PK_SSLV23_PADDING : 0;

    key = func_006F7038(rsa);
    if (key && func_006EDDB8(key, output, &written, ~(u32)0, input, length, options) == 0) {
        result = written;
    }
    return result;
}
