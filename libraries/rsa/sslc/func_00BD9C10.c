// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD9C10.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   sk_delete_ptr: removes the first occurrence of a pointer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9C10.c. */

#include "http/ssleay_091b_types.h"

extern char *sk_delete(STACK *st, int loc);

// src: PES6 src/overlays/https/func_00BD9C10.c func_00BD9C10
char *sk_delete_ptr(STACK *st, char *p) {
    int i;
    for (i = 0; i < st->num; i++) {
        if (st->data[i] == p) {
            return sk_delete(st, i);
        }
    }

    return (void *)0;
}
