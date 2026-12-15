// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB22B8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: DSA_params_dup.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB22B8.c. */

#include "http/m2c.h"
#include "nethttp/sslc/common_global.h"

M2C_UNK ERR_put_error(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

// src: PES6 src/overlays/https/func_00BB22B8.c func_00BB22B8
s32 DSA_params_dup(s32 dsa) {
    s32 (*method)(s32);

    method = get_common_global()->dsa_params_dup;
    if (method == NULL) {
        ERR_put_error(0xA, 0x6D, 0xE, 0, 0);
        return 0;
    }
    return method(dsa);
}
