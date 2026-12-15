// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BC0AB0.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_remalloc: frees a block and allocates a new one; the contents are not kept, as in SSLeay's CRYPTO_remalloc.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC0AB0.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

// src: PES6 src/overlays/https/func_00BC0AB0.c func_00BC0AB0
char *R_remalloc(char *a, int n) {
    if (a != 0) {
        R_free((char *)a);
    }
    a = (char *)R_malloc(n);
    return a;
}
