// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAD600_1.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   crypto_sslc_null_key_exch_phase_1: the null key exchange; fills 128 bytes of output with zeros. */

#include "http/types_5.h"

extern void *memset(void *dst, s32 value, u32 length);

// src: PES6 src/overlays/https/func_00BAD600.c func_00BAD600
s32 crypto_sslc_null_key_exch_phase_1(void *context, void *out, u32 *outSize) {
    if (!memset(out, 0, 128)) {
        return 10001;
    }
    *outSize = 128;
    return 0;
}
