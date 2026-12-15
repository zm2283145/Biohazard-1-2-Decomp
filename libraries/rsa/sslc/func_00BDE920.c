// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDE920.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509v3_delete_ext: removes and returns the extension at an index.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE920.c. */

#include "http/ssleay_091b_types.h"

extern char *sk_delete(STACK *st, int loc);

// src: PES6 src/overlays/https/func_00BDE920.c func_00BDE920
X509_EXTENSION *X509v3_delete_ext(STACK *x, int loc) {
    X509_EXTENSION *ret;
    if (((x == 0) || (x->num <= loc)) || (loc < 0)) {
        return (void *)0;
    }
    ret = (X509_EXTENSION *)sk_delete(x, loc);
    return ret;
}
