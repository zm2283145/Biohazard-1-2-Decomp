// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDA038.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   sk_free: frees a stack, not its items.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDA038.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

// src: PES6 src/overlays/https/func_00BDA038.c func_00BDA038
void sk_free(STACK *st) {
    if (st == 0) {
        return;
    }
    if (st->data != 0) {
        R_free((char *)((char *)st->data));
    }
    R_free((char *)((char *)st));
}
