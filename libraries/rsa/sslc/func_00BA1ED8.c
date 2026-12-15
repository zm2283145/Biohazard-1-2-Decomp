// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA1ED8.c */
/* NETHTTP.BIN: library code: buffer_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA1ED8.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

typedef struct bio_f_buffer_ctx_struct {
    int ibuf_size;
    int obuf_size;
    char *ibuf;
    int ibuf_len;
    int ibuf_off;
    char *obuf;
    int obuf_len;
    int obuf_off;
} BIO_F_BUFFER_CTX;

// src: PES6 src/overlays/https/func_00BA1ED8.c func_00BA1ED8
int buffer_free(BIO *a) {
    BIO_F_BUFFER_CTX *b;
    if (a == 0) {
        return 0;
    }
    b = (BIO_F_BUFFER_CTX *)a->ptr;
    if (b->ibuf != 0) {
        R_free((char *)b->ibuf);
    }
    if (b->obuf != 0) {
        R_free((char *)b->obuf);
    }
    R_free((char *)a->ptr);
    a->ptr = (void *)0;
    a->init = 0;
    a->flags = 0;
    return 1;
}
