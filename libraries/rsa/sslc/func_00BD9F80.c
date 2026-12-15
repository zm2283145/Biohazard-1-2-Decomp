// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD9F80.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   sk_clear: runs func on each item and empties the stack.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9F80.c. */

#include "http/ssleay_091b_types.h"

extern void sk_zero(STACK *st);

// src: PES6 src/overlays/https/func_00BD9F80.c func_00BD9F80
void sk_clear(STACK *st, void (*func)()) {
    int i;
    if (st == 0) {
        return;
    }
    for (i = 0; i < st->num; i++) {
        if (st->data[i] != 0) {
            func(st->data[i]);
        }
    }

    sk_zero(st);
}
