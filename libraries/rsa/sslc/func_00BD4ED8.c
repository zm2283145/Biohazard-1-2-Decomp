// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD4ED8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   des_check_parity: true when every key byte has odd parity.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD4ED8.c. */

#include "http/ssleay_091b_types.h"

extern const unsigned char odd_parity[256];

// src: PES6 src/overlays/https/func_00BD4ED8.c func_00BD4ED8
int des_check_parity(des_cblock *key) {
    int i;
    for (i = 0; i < (sizeof(des_cblock)); i++) {
        if ((*key)[i] != odd_parity[(*key)[i]]) {
            return 0;
        }
    }

    return 1;
}
