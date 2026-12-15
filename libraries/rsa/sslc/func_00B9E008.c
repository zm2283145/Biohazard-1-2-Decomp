// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00B9E008.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: i2d_ASN1_OBJECT.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9E008.c. */

#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

extern void *memcpy(void *, const void *, size_t);

// src: PES6 src/overlays/https/func_00B9E008.c func_00B9E008
int i2d_ASN1_OBJECT(ASN1_OBJECT *a, unsigned char **pp) {
    unsigned char *p;
    if ((a == ((void *)0)) || (a->data == ((void *)0))) {
        return 0;
    }
    if (pp == ((void *)0)) {
        return ASN1_object_size(0, a->length, 6);
    }
    p = *pp;
    ASN1_put_object(&p, 0, a->length, 6, 0x00);
    memcpy(p, a->data, a->length);
    p += a->length;
    *pp = p;
    return a->length;
}
