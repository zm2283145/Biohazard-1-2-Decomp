// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAA5E0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BUF_MEM_grow: changes a buffer's length, zeroing reused space and reallocating with 16 spare bytes; returns the
   new length or 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA5E0.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

extern void *R_realloc(void *__r, size_t __size, size_t oldSize);

extern void *memset(void *, int, size_t);

typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;

// src: PES6 src/overlays/https/func_00BAA5E0.c func_00BAA5E0
int BUF_MEM_grow(BUF_MEM *str, int len) {
    char *ret;
    unsigned int n;
    if (str->length >= len) {
        str->length = len;
        return len;
    }
    if (str->max >= len) {
        memset(&str->data[str->length], 0, len - str->length);
        str->length = len;
        return len;
    }
    n = len + 16;
    if (str->data == ((void *)0)) {
        ret = (char *)R_malloc(n);
    } else {
        ret = (char *)R_realloc(str->data, n, str->max);
    }
    if (ret == ((void *)0)) {
        ERR_put_error(7, 100, 1 | 32, (void *)0, 0);
        len = 0;
    } else {
        str->data = ret;
        str->length = len;
        str->max = n;
    }
    return len;
}
