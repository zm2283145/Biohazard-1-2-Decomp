// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE2B70.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   i2d_X509_VAL: DER encoding of a validity period.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE2B70.c. */

#include "http/ssleay_091b_types.h"

extern int i2d_ASN1_UTCTIME(ASN1_STRING *a, unsigned char **pp);

extern void ASN1_put_object(unsigned char **pp, int constructed, int length, int tag, int xclass);

extern int ASN1_object_size(int constructed, int length, int tag);

// src: PES6 src/overlays/https/func_00BE2B70.c func_00BE2B70
int i2d_X509_VAL(X509_VAL *a, unsigned char **pp) {
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == 0) {
        return 0;
    }
    ret += i2d_ASN1_UTCTIME(a->notBefore, (void *)0);
    ret += i2d_ASN1_UTCTIME(a->notAfter, (void *)0);
    r = ASN1_object_size(1, ret, 16);
    if (pp == 0) {
        return r;
    }
    p = *pp;
    ASN1_put_object(&p, 1, ret, 16, 0x00);
    i2d_ASN1_UTCTIME(a->notBefore, &p);
    i2d_ASN1_UTCTIME(a->notAfter, &p);
    *pp = p;
    return r;
}
