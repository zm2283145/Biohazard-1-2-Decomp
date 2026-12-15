// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDFF50.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   i2d_X509_ALGOR: DER encoding of an algorithm identifier and its parameter.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDFF50.c. */

#include "http/ssleay_091b_types.h"

extern int i2d_ASN1_TYPE(ASN1_TYPE *a, unsigned char **pp);

extern int i2d_ASN1_OBJECT(ASN1_OBJECT *a, unsigned char **pp);

extern void ASN1_put_object(unsigned char **pp, int constructed, int length, int tag, int xclass);

extern int ASN1_object_size(int constructed, int length, int tag);

// src: PES6 src/overlays/https/func_00BDFF50.c func_00BDFF50
int i2d_X509_ALGOR(X509_ALGOR *a, unsigned char **pp) {
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == 0) {
        return 0;
    }
    ret += i2d_ASN1_OBJECT(a->algorithm, (void *)0);
    if (a->parameter != 0) {
        ret += i2d_ASN1_TYPE(a->parameter, (void *)0);
    }
    r = ASN1_object_size(1, ret, 16);
    if (pp == 0) {
        return r;
    }
    p = *pp;
    ASN1_put_object(&p, 1, ret, 16, 0x00);
    i2d_ASN1_OBJECT(a->algorithm, &p);
    if (a->parameter != 0) {
        i2d_ASN1_TYPE(a->parameter, &p);
    }
    *pp = p;
    return r;
}
