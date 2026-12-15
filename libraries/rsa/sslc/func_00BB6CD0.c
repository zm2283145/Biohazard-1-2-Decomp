// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB6CD0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   MD2_Final: pads, appends the checksum block and writes the 16-byte digest.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6CD0.c. */

#include "http/ssleay_091b_types.h"

extern void *memset(void *, int, size_t);

extern void md2_block(MD2_CTX *c, unsigned char *d);

/* @bug: the closing memset wipes the local pointer c (sizeof(c)), not the context. SSLeay does the same. */
// src: PES6 src/overlays/https/func_00BB6CD0.c func_00BB6CD0
void MD2_Final(unsigned char *md, MD2_CTX *c) {
    int i;
    int v;
    register unsigned char *cp;
    register unsigned int *p1;
    register unsigned int *p2;
    cp = c->data;
    p1 = c->state;
    p2 = c->cksm;
    v = 16 - c->num;
    for (i = c->num; i < 16; i++) {
        cp[i] = (unsigned char)v;
    }

    md2_block(c, cp);
    for (i = 0; i < 16; i++) {
        cp[i] = (unsigned char)p2[i];
    }

    md2_block(c, cp);
    for (i = 0; i < 16; i++) {
        md[i] = (unsigned char)(p1[i] & 0xff);
    }

    memset((char *)(&c), 0, sizeof(c));
}
