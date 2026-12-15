// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9DAC0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_dup.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9DAC0.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

// src: PES6 src/overlays/https/func_00B9DAC0.c func_00B9DAC0
char *ASN1_dup(int (*i2d)(), char *(*d2i)(), char *x) {
    unsigned char *b;
    unsigned char *p;
    long i;
    char *ret;
    if (x == ((void *)0)) {
        return (void *)0;
    }
    i = (long)i2d(x, (void *)0);
    b = (unsigned char *)R_malloc(((unsigned int)i) + 10);
    if (b == ((void *)0)) {
        ERR_put_error(13, 106, 1 | 32, (void *)0, 0);
        return (void *)0;
    }
    p = b;
    i = i2d(x, &p);
    p = b;
    ret = d2i((void *)0, &p, i);
    R_free((char *)((char *)b));
    return ret;
}
