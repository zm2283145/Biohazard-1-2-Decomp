// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BD9B10.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   sk_insert: inserts a pointer at a position (outside the stack: at the end), doubling the array when full.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9B10.c. */

#include "nethttp/sslc/stack.h"

typedef unsigned int size_t;

extern void *R_realloc(void *__r, size_t __size, size_t oldBytes);

// src: PES6 src/overlays/https/func_00BD9B10.c func_00BD9B10
int sk_insert(STACK *st, char *data, int loc) {
    char **s;
    if (st->num_alloc <= (st->num + 1)) {
        s = (char **)R_realloc(st->data, sizeof(*s) * st->num_alloc * 2, sizeof(*s) * st->num_alloc);
        if (s == ((void *)0)) {
            return 0;
        }
        st->data = s;
        st->num_alloc *= 2;
    }
    if ((loc >= ((int)st->num)) || (loc < 0)) {
        st->data[st->num] = data;
    } else {
        int i;
        char **f;
        char **t;
        f = st->data - 1;
        t = st->data;
        for (i = st->num; i > loc; i--) {
            t[i] = f[i];
        }

        st->data[loc] = data;
    }
    st->num++;
    st->sorted = 0;
    return st->num;
}
