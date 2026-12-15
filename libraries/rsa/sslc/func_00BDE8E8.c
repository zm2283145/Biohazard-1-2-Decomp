// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDE8E8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509v3_get_ext: the extension at an index, or null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE8E8.c. */

#include "http/ssleay_091b_types.h"

// src: PES6 src/overlays/https/func_00BDE8E8.c func_00BDE8E8
X509_EXTENSION *X509v3_get_ext(STACK *x, int loc) {
    if (((x == 0) || (x->num <= loc)) || (loc < 0)) {
        return (void *)0;
    } else {
        return (X509_EXTENSION *)x->data[loc];
    }
}
