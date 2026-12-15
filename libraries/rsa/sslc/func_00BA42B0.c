// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA42B0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_clear_free: wipes a number's words and its header, then frees whichever of the two the number owns.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA42B0.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

extern void *memset(void *, int, size_t);

// src: PES6 src/overlays/https/func_00BA42B0.c func_00BA42B0
void BN_clear_free(BIGNUM *a) {
    int i;
    if (a == 0) {
        return;
    }
    if (a->d != 0) {
        memset(a->d, 0, a->max * (sizeof(a->d[0])));
        if (!(a->flags & 0x02)) {
            R_free((char *)a->d);
        }
    }
    i = a->flags & 0x01;
    memset(a, 0, sizeof(BIGNUM));
    if (i) {
        R_free((char *)a);
    }
}
