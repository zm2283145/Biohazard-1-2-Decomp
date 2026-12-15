// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD9F40.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   sk_zero: empties a stack without freeing its items.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9F40.c. */

#include "http/ssleay_091b_types.h"

extern void *memset(void *, int, size_t);

// src: PES6 src/overlays/https/func_00BD9F40.c func_00BD9F40
void sk_zero(STACK *st) {
    if (st == 0) {
        return;
    }
    if (st->num <= 0) {
        return;
    }
    memset((char *)st->data, 0, (sizeof(st->data)) * st->num);
    st->num = 0;
}
