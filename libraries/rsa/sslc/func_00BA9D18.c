// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA9D18.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   mem_free: the memory BIO's destructor.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9D18.c. */

#include "http/ssleay_091b_types.h"

extern void BUF_MEM_free(BUF_MEM *a);

// src: PES6 src/overlays/https/func_00BA9D18.c func_00BA9D18
int mem_free(BIO *a) {
    if (a == 0) {
        return 0;
    }
    if (a->shutdown) {
        if (a->init && (a->ptr != 0)) {
            BUF_MEM_free((BUF_MEM *)a->ptr);
            a->ptr = (void *)0;
        }
    }
    return 1;
}
