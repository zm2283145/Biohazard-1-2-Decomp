// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BD9A70.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   sk_new: an empty stack with room for 40 pointers and an optional comparison.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9A70.c. */

#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/stack.h"

typedef unsigned int size_t;

// src: PES6 src/overlays/https/func_00BD9A70.c func_00BD9A70
STACK *sk_new(int (*c)()) {
    STACK *ret;
    int i;
    if ((ret = (STACK *)R_malloc(sizeof(STACK))) == ((void *)0)) {
        goto err0;
    }
    if ((ret->data = (char **)R_malloc((sizeof(char *)) * 40)) == ((void *)0)) {
        goto err1;
    }
    for (i = 0; i < 40; i++) {
        ret->data[i] = (void *)0;
    }

    ret->comp = c;
    ret->num_alloc = 40;
    ret->num = 0;
    ret->sorted = 0;
    return ret;
err1:
    R_free((char *)((char *)ret));

err0:
    return (void *)0;
}
