// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAA530.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BUF_MEM_new: allocates an empty growable buffer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA530.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;

// src: PES6 src/overlays/https/func_00BAA530.c func_00BAA530
BUF_MEM *BUF_MEM_new() {
    BUF_MEM *ret;
    ret = (BUF_MEM *)R_malloc(sizeof(BUF_MEM));
    if (ret == ((void *)0)) {
        ERR_put_error(7, 101, 1 | 32, (void *)0, 0);
        return (void *)0;
    }
    ret->length = 0;
    ret->max = 0;
    ret->data = (void *)0;
    return ret;
}
