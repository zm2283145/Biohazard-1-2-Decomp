// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB2030.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: DSA_size.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2030.c. */

#include "http/m2c.h"
#include "nethttp/sslc/common_global.h"

M2C_UNK ERR_put_error(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

// src: PES6 src/overlays/https/func_00BB2030.c func_00BB2030
s32 DSA_size(s32 dsa) {
    s32 (*method)(s32);

    method = get_common_global()->dsa_size;
    if (method == NULL) {
        ERR_put_error(0xA, 0x6B, 0xE, 0, 0);
        return -1;
    }
    return method(dsa);
}
