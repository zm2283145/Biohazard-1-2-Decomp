// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAA588.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BUF_MEM_free: wipes and frees a buffer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA588.c. */

#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

extern void *memset(void *, int, size_t);

typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;

// src: PES6 src/overlays/https/func_00BAA588.c func_00BAA588
void BUF_MEM_free(BUF_MEM *a) {
    if (a == 0) {
        return;
    }
    if (a->data != 0) {
        memset(a->data, 0, (unsigned int)a->max);
        R_free(a->data);
    }
    R_free(a);
}
