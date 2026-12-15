// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE0C60.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   i2d_X509_REVOKED: DER encoding of one revoked-certificate entry.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE0C60.c. */

#include "http/ssleay_091b_types.h"

extern int i2d_ASN1_INTEGER(ASN1_STRING *a, unsigned char **pp);

extern int i2d_ASN1_UTCTIME(ASN1_STRING *a, unsigned char **pp);

extern void ASN1_put_object(unsigned char **pp, int constructed, int length, int tag, int xclass);

extern int ASN1_object_size(int constructed, int length, int tag);

extern int i2d_X509_EXTENSION(X509_EXTENSION *a, unsigned char **pp);

// src: PES6 src/overlays/https/func_00BE0C60.c func_00BE0C60
int i2d_X509_REVOKED(X509_REVOKED *a, unsigned char **pp) {
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == 0) {
        return 0;
    }
    ret += i2d_ASN1_INTEGER(a->serialNumber, (void *)0);
    ret += i2d_ASN1_UTCTIME(a->revocationDate, (void *)0);
    if ((a->extensions != 0) && (a->extensions->num != 0)) {
        ret += i2d_ASN1_SET(a->extensions, (void *)0, i2d_X509_EXTENSION, 16, 0x00);
    }
    r = ASN1_object_size(1, ret, 16);
    if (pp == 0) {
        return r;
    }
    p = *pp;
    ASN1_put_object(&p, 1, ret, 16, 0x00);
    i2d_ASN1_INTEGER(a->serialNumber, &p);
    i2d_ASN1_UTCTIME(a->revocationDate, &p);
    if ((a->extensions != 0) && (a->extensions->num != 0)) {
        i2d_ASN1_SET(a->extensions, &p, i2d_X509_EXTENSION, 16, 0x00);
    }
    *pp = p;
    return r;
}
