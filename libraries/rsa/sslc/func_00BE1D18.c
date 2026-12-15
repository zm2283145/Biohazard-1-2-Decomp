// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE1D18.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   i2d_X509_EXTENSION: DER encoding of an extension, one pass to measure and one to write.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1D18.c. */

#include "http/ssleay_091b_types.h"

extern int i2d_ASN1_OBJECT(ASN1_OBJECT *a, unsigned char **pp);

extern int i2d_ASN1_BOOLEAN(int a, unsigned char **pp);

extern int i2d_ASN1_OCTET_STRING(ASN1_STRING *a, unsigned char **pp);

extern void ASN1_put_object(unsigned char **pp, int constructed, int length, int tag, int xclass);

extern int ASN1_object_size(int constructed, int length, int tag);

// src: PES6 src/overlays/https/func_00BE1D18.c func_00BE1D18
int i2d_X509_EXTENSION(X509_EXTENSION *a, unsigned char **pp) {
    int k = 0;
    int r = 0;
    int ret = 0;
    unsigned char **p = (void *)0;
    if (a == 0) {
        return 0;
    }
    p = (void *)0;
    for (;;) {
        if (k) {
            r = ASN1_object_size(1, ret, 16);
            if (pp == 0) {
                return r;
            }
            p = pp;
            ASN1_put_object(p, 1, ret, 16, 0x00);
        }
        ret += i2d_ASN1_OBJECT(a->object, p);
        if (a->critical || a->netscape_hack) {
            ret += i2d_ASN1_BOOLEAN(a->critical, p);
        }
        ret += i2d_ASN1_OCTET_STRING(a->value, p);
        if (k++) {
            return r;
        }
    }
}
