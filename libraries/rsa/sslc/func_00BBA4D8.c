// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BBA4D8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_PKEY_cmp_parameters: 0 when two DSA keys share their parameters, 1 when they differ, -1 for other key types.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA4D8.c. */

#include "http/ssleay_091b_types.h"

extern int BN_cmp(BIGNUM *a, BIGNUM *b);

// src: PES6 src/overlays/https/func_00BBA4D8.c func_00BBA4D8
int EVP_PKEY_cmp_parameters(EVP_PKEY *a, EVP_PKEY *b) {
    if ((a->type == 116) && (b->type == 116)) {
        if ((BN_cmp(a->pkey.dsa->p, b->pkey.dsa->p) || BN_cmp(a->pkey.dsa->q, b->pkey.dsa->q)) ||
            BN_cmp(a->pkey.dsa->g, b->pkey.dsa->g)) {
            return 1;
        }
        return 0;
    }
    return -1;
}
