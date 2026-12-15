// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BBA490.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_PKEY_missing_parameters: true for a DSA key without all of p, q and g.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA490.c. */

#include "http/ssleay_091b_types.h"

// src: PES6 src/overlays/https/func_00BBA490.c func_00BBA490
int EVP_PKEY_missing_parameters(EVP_PKEY *pkey) {
    if (pkey->type == 116) {
        DSA *dsa;
        dsa = pkey->pkey.dsa;
        if (((dsa->p == 0) || (dsa->q == 0)) || (dsa->g == 0)) {
            return 1;
        }
    }
    return 0;
}
