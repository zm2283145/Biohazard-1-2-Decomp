// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB21B8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   DSA_verify: verifies through the verify method in RCOM's common data; -1 when there is none.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB21B8.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BAD1A0 get_common_global
#define func_00BB3380 ERR_put_error
#include "http/signature_methods.h"

// src: PES6 src/overlays/https/func_00BB21B8.c func_00BB21B8
s32 DSA_verify(s32 type, const u8 *digest, u32 length, const u8 *signature, u32 size, void *key) {
    PalVerifyMethod method = get_common_global()->verify;
    if (!method) {
        ERR_put_error(10, 108, 14, 0, 0);
        return -1;
    }
    return method(type, digest, length, signature, size, key);
}
