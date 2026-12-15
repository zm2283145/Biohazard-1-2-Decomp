// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA93A8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   file_write: the file BIO's write; reports all of the bytes or none.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA93A8.c. */

#include "http/ssleay_091b_types.h"

extern size_t Libc_Fwrite(const void *, size_t _size, size_t _n, FILE *);

// src: PES6 src/overlays/https/func_00BA93A8.c func_00BA93A8
int file_write(BIO *b, char *in, int inl) {
    int ret = 0;
    if (b->init && (in != 0)) {
        if (Libc_Fwrite(in, (int)inl, 1, (FILE *)b->ptr)) {
            ret = inl;
        }
    }
    return ret;
}
