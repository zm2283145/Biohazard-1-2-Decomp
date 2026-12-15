// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD96F0_1.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_EVP_PKEY_copy_parameters: EVP_PKEY_copy_parameters when DSA is enabled, else 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD96F0.c. */

#include "http/m2c.h"

s32 EVP_PKEY_copy_parameters(s32, s32);

s32 SSL_feature_test(M2C_UNK);

// src: PES6 src/overlays/https/func_00BD96F0.c func_00BD96F0
s32 SSL_EVP_PKEY_copy_parameters(s32 to, s32 from) {
    if (SSL_feature_test(2) != 0) {
        return EVP_PKEY_copy_parameters(to, from);
    }
    return 0;
}
