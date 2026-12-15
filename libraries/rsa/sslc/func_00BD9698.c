// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD9698.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_EVP_PKEY_size: EVP_PKEY_size, giving 0 for a DSA key when DSA is not enabled (feature 2).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9698.c. */

#include "http/m2c.h"

s32 EVP_PKEY_size(s32 *);

s32 SSL_feature_test(M2C_UNK);

// src: PES6 src/overlays/https/func_00BD9698.c func_00BD9698
s32 SSL_EVP_PKEY_size(s32 *key) {
    if (key != NULL) {
        if ((*key != 0x74) || (SSL_feature_test(2) != 0)) {
            return EVP_PKEY_size(key);
        }
        return 0;
    }
    return 0;
}
