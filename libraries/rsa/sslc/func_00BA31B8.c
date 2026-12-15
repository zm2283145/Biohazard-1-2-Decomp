// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA31B8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BIO_free_all.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA31B8.c. */

#include "http/ssleay_091b_types.h"

extern int BIO_free(BIO *a);

// src: PES6 src/overlays/https/func_00BA31B8.c func_00BA31B8
void BIO_free_all(BIO *bio) {
    BIO *b;
    int ref;
    while (bio != 0) {
        b = bio;
        ref = b->references;
        bio = bio->next_bio;
        BIO_free(b);
        if (ref > 1) {
            break;
        }
    }
}
