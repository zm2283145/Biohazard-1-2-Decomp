// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCBAF8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl3_final_finish_mac: the FINISHED value, the MD5 handshake MAC followed by the SHA-1 one; 0 when either fails.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCBAF8.c. */

#include "http/types_5.h"

extern s32 ssl3_handshake_mac(void *, const void *, const void *, s32, u8 *);

// src: PES6 src/overlays/https/func_00BCBAF8.c func_00BCBAF8
s32 ssl3_final_finish_mac(void *ssl, const void *first, const void *second, const void *data, s32 size, u8 *out) {
    s32 a, b;
    a = ssl3_handshake_mac(ssl, first, data, size, out);
    if (a) {
        b = ssl3_handshake_mac(ssl, second, data, size, out + a);
        if (b) {
            return a + b;
        }
    }
    return 0;
}
