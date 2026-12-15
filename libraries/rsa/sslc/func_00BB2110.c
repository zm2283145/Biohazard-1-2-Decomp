// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB2110.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   DSA_sign: signs through the signing method in RCOM's common data; -1 when there is none.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2110.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BAD1A0 get_common_global
#define func_00BB3380 ERR_put_error
#include "http/signature_methods.h"

// src: PES6 src/overlays/https/func_00BB2110.c func_00BB2110
s32 DSA_sign(s32 type, const u8 *digest, u32 length, u8 *signature, u32 *size, void *key) {
    PalSignMethod method = get_common_global()->sign;
    if (!method) {
        ERR_put_error(10, 105, 14, 0, 0);
        return -1;
    }
    return method(type, digest, length, signature, size, key);
}
