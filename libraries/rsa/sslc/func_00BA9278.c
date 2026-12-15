// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA9278.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BIO_new_fp: a file BIO wrapped around an open stream.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9278.c. */

#include "http/ssleay_091b_types.h"

extern BIO *BIO_new(BIO_METHOD *type);

extern long BIO_ctrl(BIO *bp, int cmd, long larg, char *parg);

extern BIO_METHOD *BIO_s_file();

// src: PES6 src/overlays/https/func_00BA9278.c func_00BA9278
BIO *BIO_new_fp(FILE *stream, int close_flag) {
    BIO *ret;
    if ((ret = BIO_new(BIO_s_file())) == 0) {
        return (void *)0;
    }
    BIO_ctrl(ret, 106, close_flag, (char *)stream);
    return ret;
}
