// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB6958.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   MD2_Init: clears an MD2 context.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6958.c. */

#include "http/ssleay_091b_types.h"

extern void *memset(void *, int, size_t);

// src: PES6 src/overlays/https/func_00BB6958.c func_00BB6958
void MD2_Init(MD2_CTX *c) {
    c->num = 0;
    memset(c->state, 0, 16 * (sizeof(unsigned int)));
    memset(c->cksm, 0, 16 * (sizeof(unsigned int)));
    memset(c->data, 0, 16);
}
