// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BC6F30.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   i2d_RSAPublicKey: encodes a public key as PKCS#1 DER and returns its length, or -1. */

/* the shared headers below still use these donor placeholders */
#define func_00BBF920 PK_encode_rsa_public_key
#include "http/rsa_encoding.h"

/* @bug: *output is not advanced past the key, unlike SSLeay's i2d functions. */
// src: PES6 src/overlays/https/func_00BC6F30.c func_00BC6F30
s32 i2d_RSAPublicKey(struct rsa_st *rsa, u8 **output) {
    u64 written;
    s32 length = -1;

    if (!PK_encode_rsa_public_key(((struct HttpsExtendedPropertyContext *)rsa)->parameters, 0, &written, 0)) {
        length = (s32)written;
        if (output && PK_encode_rsa_public_key(((struct HttpsExtendedPropertyContext *)rsa)->parameters, *output,
                                               &written, written)) {
            length = -1;
        }
    }
    return length;
}
