// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA9368.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   file_read: the file BIO's read, through fread.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9368.c. */

#include "http/ssleay_091b_types.h"

extern size_t fread(void *, size_t _size, size_t _n, FILE *);

// src: PES6 src/overlays/https/func_00BA9368.c func_00BA9368
int file_read(BIO *b, char *out, int outl) {
    int ret = 0;
    if (b->init && (out != 0)) {
        ret = fread(out, 1, (int)outl, (FILE *)b->ptr);
    }
    return ret;
}
