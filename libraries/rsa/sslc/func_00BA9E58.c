// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA9E58.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   mem_write: appends bytes to the memory BIO's buffer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9E58.c. */

#include "nethttp/sslc/err.h"

typedef unsigned int size_t;

extern void *memcpy(void *, const void *, size_t);

typedef struct buf_mem_st {
    int length;
    char *data;
    unsigned char reserved_08[4];
} BUF_MEM;

extern int BUF_MEM_grow(BUF_MEM *str, int len);

typedef struct bio_st {
    unsigned char reserved_00[32];
    char *ptr;
    unsigned char reserved_24[36];
} BIO;

extern void BIO_clear_retry_flags(BIO *);

// src: PES6 src/overlays/https/func_00BA9E58.c func_00BA9E58
int mem_write(BIO *b, char *in, int inl) {
    int ret = -1;
    int blen;
    BUF_MEM *bm;
    bm = (BUF_MEM *)b->ptr;
    if (in == ((void *)0)) {
        ERR_put_error(32, 111, 109, (void *)0, 0);
        goto end;
    }
    BIO_clear_retry_flags(b);
    blen = bm->length;
    if (BUF_MEM_grow(bm, blen + inl) != (blen + inl)) {
        goto end;
    }
    memcpy(&bm->data[blen], in, inl);
    ret = inl;
end:
    return ret;
}
