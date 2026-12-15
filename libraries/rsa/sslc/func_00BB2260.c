// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB2260.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: DSA_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2260.c. */

#include "http/m2c.h"
#include "nethttp/sslc/common_global.h"

extern void ERR_put_error(s32, s32, s32, s32, s32);

// src: PES6 src/overlays/https/func_00BB2260.c func_00BB2260
void DSA_free(s32 dsa) {
    M2C_UNK (*method)(s32);

    method = get_common_global()->dsa_free;
    if (method == NULL) {
        ERR_put_error(0xA, 0x67, 0xE, 0, 0);
        return;
    }
    method(dsa);
}
