// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BBA7F0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_PKEY_free_it: frees the RSA, DSA or DH structure an EVP key holds.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA7F0.c. */

#include "http/ssleay_091b_types.h"

extern void RSA_free(RSA *r);

extern void DSA_free(DSA *r);

extern void DH_free(DH *dh);

// src: PES6 src/overlays/https/func_00BBA7F0.c func_00BBA7F0
void EVP_PKEY_free_it(EVP_PKEY *x) {
    switch (x->type) {
    case 6:

    case 19:
        RSA_free(x->pkey.rsa);
        break;

    case 116:

    case 66:

    case 113:

    case 70:
        DSA_free(x->pkey.dsa);
        break;

    case 28:
        DH_free(x->pkey.dh);
        break;
    }
}
