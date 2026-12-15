// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB6148.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   lh_free: frees the chain nodes, the buckets and the table; not the stored items.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6148.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

// src: PES6 src/overlays/https/func_00BB6148.c func_00BB6148
void lh_free(LHASH *lh) {
    unsigned int i;
    LHASH_NODE *n;
    LHASH_NODE *nn;
    for (i = 0; i < lh->num_nodes; i++) {
        n = lh->b[i];
        while (n != 0) {
            nn = n->next;
            R_free((char *)n);
            n = nn;
        }
    }

    R_free((char *)((char *)lh->b));
    R_free((char *)((char *)lh));
}
