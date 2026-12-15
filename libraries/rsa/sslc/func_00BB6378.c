// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB6378.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   lh_retrieve: the stored item equal to data, or null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6378.c. */

#include "http/ssleay_091b_types.h"

extern LHASH_NODE **getrn(LHASH *lh, char *data, unsigned long *rhash);

// src: PES6 src/overlays/https/func_00BB6378.c func_00BB6378
char *lh_retrieve(LHASH *lh, char *data) {
    unsigned long hash;
    LHASH_NODE **rn;
    char *ret;
    lh->error = 0;
    rn = getrn(lh, data, &hash);
    if ((*rn) == 0) {
        lh->num_retrieve_miss++;
        return (void *)0;
    } else {
        ret = (*rn)->data;
        lh->num_retrieve++;
    }
    return ret;
}
