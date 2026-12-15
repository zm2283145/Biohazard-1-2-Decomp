// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD9F08.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   sk_pop: removes the last item.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9F08.c. */

#include "http/ssleay_091b_types.h"

extern char *sk_delete(STACK *st, int loc);

// src: PES6 src/overlays/https/func_00BD9F08.c func_00BD9F08
char *sk_pop(STACK *st) {
    if (st == 0) {
        return (void *)0;
    }
    if (st->num <= 0) {
        return (void *)0;
    }
    return sk_delete(st, st->num - 1);
}
