// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB63D8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   lh_doall_arg: calls func(item, arg) on every stored item, last bucket first.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB63D8.c. */

#include "http/ssleay_091b_types.h"

// src: PES6 src/overlays/https/func_00BB63D8.c func_00BB63D8
void lh_doall_arg(LHASH *lh, void (*func)(), char *arg) {
    int i;
    LHASH_NODE *a;
    LHASH_NODE *n;
    for (i = lh->num_nodes - 1; i >= 0; i--) {
        a = lh->b[i];
        while (a != 0) {
            n = a->next;
            func(a->data, arg);
            a = n;
        }
    }
}
