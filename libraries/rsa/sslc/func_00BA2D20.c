// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA2D20.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BIO_write.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA2D20.c. */

#include "nethttp/sslc/err.h"

typedef struct bio_method_st {
    unsigned char reserved_00[8];
    int (*bwrite)();
    unsigned char reserved_0c[24];
} BIO_METHOD;

typedef struct bio_st {
    BIO_METHOD *method;
    long (*callback)(struct bio_st *, int, char *, int, long, long);
    unsigned char reserved_08[4];
    int init;
    unsigned char reserved_10[4];
    int flags;
    unsigned char reserved_18[20];
    int references;
    unsigned char reserved_30[8];
    unsigned long num_write;
    unsigned char reserved_40[8];
} BIO;

extern long BIO_ctrl(BIO *, int, long, void *);

// src: PES6 src/overlays/https/func_00BA2D20.c func_00BA2D20
int BIO_write(BIO *b, char *in, int inl) {
    int i;
    long (*cb)();
    if (b == ((void *)0)) {
        return 0;
    }
    cb = b->callback;
    if ((b->method == ((void *)0)) || (b->method->bwrite == ((void *)0))) {
        ERR_put_error(32, 106, 111, (void *)0, 0);
        return -2;
    }
    if ((cb != ((void *)0)) && ((i = (int)cb(b, 0x03, in, inl, 0L, 1L)) <= 0)) {
        return i;
    }
    if (!b->init) {
        ERR_put_error(32, 106, 110, (void *)0, 0);
        return -2;
    }
    i = b->method->bwrite(b, in, inl);
    if (i > 0) {
        b->num_write += (unsigned long)i;
    }
    if (b->flags & 0x10) {
        if ((i = BIO_ctrl(b, 11, 0, 0)) <= 0) {
            return i;
        }
    }
    if (b->references <= 0) {
        ERR_put_error(32, 106, 42, 0, 0);
        return 0;
    }
    if (cb != ((void *)0)) {
        i = (int)cb(b, 0x03 | 0x80, in, inl, 0L, (long)i);
    }
    return i;
}
