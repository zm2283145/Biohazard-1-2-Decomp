// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAD648_1.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   crypto_sslc_null_key_exch_phase_2: the null key exchange; fills 256 bytes of output with zeros. */

#include "http/types_5.h"

extern void *memset(void *dst, s32 value, u32 length);

// src: PES6 src/overlays/https/func_00BAD648.c func_00BAD648
s32 crypto_sslc_null_key_exch_phase_2(void *context, const void *input, u32 length, void *out, u32 *outSize) {
    if (!memset(out, 0, 256)) {
        return 10001;
    }
    *outSize = 256;
    return 0;
}
