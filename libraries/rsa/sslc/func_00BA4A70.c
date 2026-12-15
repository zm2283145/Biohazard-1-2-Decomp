// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA4A70.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_ucmp: compares two magnitudes.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4A70.c. */

#include "http/ssleay_091b_types.h"

// src: PES6 src/overlays/https/func_00BA4A70.c func_00BA4A70
int BN_ucmp(BIGNUM *a, BIGNUM *b) {
    int i;
    unsigned long t1;
    unsigned long t2;
    unsigned long *ap;
    unsigned long *bp;
    i = a->top - b->top;
    if (i != 0) {
        return i;
    }
    ap = a->d;
    bp = b->d;
    for (i = a->top - 1; i >= 0; i--) {
        t1 = ap[i];
        t2 = bp[i];
        if (t1 != t2) {
            return (t1 > t2) ? (1) : (-1);
        }
    }

    return 0;
}
