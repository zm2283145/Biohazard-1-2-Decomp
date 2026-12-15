// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCEF68.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl_bad_method: reports the use of an unusable protocol method.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCEF68.c. */

#include "http/m2c.h"

M2C_UNK ERR_put_error(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

// src: PES6 src/overlays/https/func_00BCEF68.c func_00BCEF68
s32 ssl_bad_method(void) {
    ERR_put_error(0x14, 0xA1, 0x22, 0, 0);
    return 0;
}
