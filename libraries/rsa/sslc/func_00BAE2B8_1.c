// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAE2B8_1.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   crypto_sslc_rsa_set_info: accepts property 1 and rejects the others with 0x2722, without storing anything. */

#include "http/key_object.h"

// src: PES6 src/overlays/https/func_00BAE2B8.c func_00BAE2B8
s32 crypto_sslc_rsa_set_info(KeyOwner *owner, s32 property, void *value) {
    return property == 1 ? 0 : 0x2722;
}
