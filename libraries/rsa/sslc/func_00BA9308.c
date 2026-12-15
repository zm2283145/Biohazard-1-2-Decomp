// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA9308.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   file_free: the file BIO's destructor; closes the stream when the BIO owns it.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9308.c. */

#include "http/ssleay_091b_types.h"

extern int fclose(FILE *);

// src: PES6 src/overlays/https/func_00BA9308.c func_00BA9308
int file_free(BIO *a) {
    if (a == 0) {
        return 0;
    }
    if (a->shutdown) {
        if (a->init && (a->ptr != 0)) {
            fclose((FILE *)a->ptr);
            a->ptr = (void *)0;
        }
        a->init = 0;
    }
    return 1;
}
