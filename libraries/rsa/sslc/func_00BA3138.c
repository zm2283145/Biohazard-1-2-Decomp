// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA3138.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BIO_pop.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA3138.c. */

#include "http/ssleay_091b_types.h"

extern long BIO_ctrl(BIO *b, int cmd, long larg, char *parg);

// src: PES6 src/overlays/https/func_00BA3138.c func_00BA3138
BIO *BIO_pop(BIO *b) {
    BIO *ret;
    if (b == 0) {
        return (void *)0;
    }
    ret = b->next_bio;
    if (b->prev_bio != 0) {
        b->prev_bio->next_bio = b->next_bio;
    }
    if (b->next_bio != 0) {
        b->next_bio->prev_bio = b->prev_bio;
    }
    b->next_bio = (void *)0;
    b->prev_bio = (void *)0;
    BIO_ctrl(b, 7, 0, (void *)0);
    return ret;
}
