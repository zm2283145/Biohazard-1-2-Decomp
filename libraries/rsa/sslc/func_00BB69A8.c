// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB69A8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   MD2_Update: hashes bytes, keeping a partial 16-byte block.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB69A8.c. */

#include "http/ssleay_091b_types.h"

extern void *memcpy(void *, const void *, size_t);

extern void md2_block(MD2_CTX *c, unsigned char *d);

// src: PES6 src/overlays/https/func_00BB69A8.c func_00BB69A8
void MD2_Update(MD2_CTX *c, register unsigned char *data, unsigned long len) {
    register unsigned char *p;
    if (len == 0) {
        return;
    }
    p = c->data;
    if (c->num != 0) {
        if ((c->num + len) >= 16) {
            memcpy(&p[c->num], data, 16 - c->num);
            md2_block(c, c->data);
            data += 16 - c->num;
            len -= 16 - c->num;
            c->num = 0;
        } else {
            memcpy(&p[c->num], data, (int)len);
            c->num += (int)len;
            return;
        }
    }
    while (len >= 16) {
        md2_block(c, data);
        data += 16;
        len -= 16;
    }

    memcpy(p, data, (int)len);
    c->num = (int)len;
}
