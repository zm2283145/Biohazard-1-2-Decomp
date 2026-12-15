// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BD9C70.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   sk_delete: removes and returns the pointer at an index.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9C70.c. */

#include "http/ssleay_091b_types.h"

// src: PES6 src/overlays/https/func_00BD9C70.c func_00BD9C70
char *sk_delete(STACK *stack, int index) {
    char *item;
    int i, last;
    if (stack->num == 0 || index < 0 || index >= stack->num) {
        return 0;
    }
    item = stack->data[index];
    if (index != stack->num - 1) {
        last = stack->num - 1;
        for (i = index; i < last; i++) {
            stack->data[i] = stack->data[i + 1];
        }
    }
    stack->num--;
    return item;
}
