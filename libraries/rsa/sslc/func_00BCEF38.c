// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCEF38.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl_undefined_function: reports a call the protocol method does not support.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCEF38.c. */

#include "http/m2c.h"

M2C_UNK ERR_put_error(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

// src: PES6 src/overlays/https/func_00BCEF38.c func_00BCEF38
s32 ssl_undefined_function(void) {
    ERR_put_error(0x14, 0xC6, 0x22, 0, 0);
    return 0;
}
