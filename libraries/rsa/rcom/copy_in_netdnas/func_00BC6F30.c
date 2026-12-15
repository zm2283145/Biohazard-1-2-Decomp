// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BC6F30.c */
/* netdnas: DER-encodes an RSA public key: returns the length, writing the bytes when a buffer is given, or -1. */

#include "ssl/netdnas_sslc.h"

extern s32 func_006EF8D8(void *eitems, u8 *output, u64 *written, u64 capacity); /* PK_encode_rsa_public_key */

/* likely: i2d_RSAPublicKey (high; same instructions as nethttp's i2d_RSAPublicKey; name held: already a symbol of
   the game) */
// src: PES6 src/overlays/https/func_00BC6F30.c func_00BC6F30
s32 func_006F6EE8(SslcRsa *rsa, u8 **output) {
    u64 written;
    s32 length = -1;

    if (!func_006EF8D8(rsa->unk04, 0, &written, 0)) {
        length = (s32)written;
        if (output && func_006EF8D8(rsa->unk04, *output, &written, written)) {
            length = -1;
        }
    }
    return length;
}
