// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BBF920_2.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   PK_decode_rsa_private_key: PKCS#1 DER decoding of an RSA private key through OP_decode.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBF920.c. */

#include "http/m2c.h"

extern s32 OP_rsa_pkcs1_private_key_decode(void);

s32 OP_decode(M2C_UNK, s32, s32, s32, s32, s32);

// src: PES6 src/overlays/https/func_00BBF920.c func_00BBF920
s32 PK_decode_rsa_private_key(s32 key, s32 buffer, s32 length, s32 mode) {
    return OP_decode(0, OP_rsa_pkcs1_private_key_decode(), key, buffer, length, mode);
}
