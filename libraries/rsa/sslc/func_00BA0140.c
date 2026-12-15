// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA0140.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: i2d_ASN1_SET.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA0140.c. */

#include "http/ssleay_091b_types.h"

extern void ASN1_put_object(unsigned char **pp, int constructed, int length, int tag, int xclass);

extern int ASN1_object_size(int constructed, int length, int tag);

// src: PES6 src/overlays/https/func_00BA0140.c func_00BA0140
int i2d_ASN1_SET(STACK *a, unsigned char **pp, int (*func)(), int ex_tag, int ex_class) {
    int ret = 0;
    int r;
    int i;
    unsigned char *p;
    if (a == 0) {
        return 0;
    }
    for (i = a->num - 1; i >= 0; i--) {
        ret += func(a->data[i], (void *)0);
    }

    r = ASN1_object_size(1, ret, ex_tag);
    if (pp == 0) {
        return r;
    }
    p = *pp;
    ASN1_put_object(&p, 1, ret, ex_tag, ex_class);
    for (i = 0; i < a->num; i++) {
        func(a->data[i], &p);
    }

    *pp = p;
    return r;
}
