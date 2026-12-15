// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9F7B8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: i2d_X509_NAME_ENTRY.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F7B8.c. */

#include "nethttp/sslc/asn1.h"

extern int i2d_ASN1_OBJECT(ASN1_OBJECT *a, unsigned char **pp);

extern int i2d_ASN1_PRINTABLE(ASN1_STRING *a, unsigned char **pp);

typedef struct X509_name_entry_st {
    unsigned char reserved_0000[4];
    ASN1_OBJECT *object;
    ASN1_STRING *value;
    unsigned char reserved_000c[4];
} X509_NAME_ENTRY;

// src: PES6 src/overlays/https/func_00B9F7B8.c func_00B9F7B8
int i2d_X509_NAME_ENTRY(X509_NAME_ENTRY *a, unsigned char **pp) {
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == ((void *)0)) {
        return 0;
    }
    ret += i2d_ASN1_OBJECT(a->object, (void *)0);
    ret += i2d_ASN1_PRINTABLE(a->value, (void *)0);
    r = ASN1_object_size(1, ret, 16);
    if (pp == ((void *)0)) {
        return r;
    }
    p = *pp;
    ASN1_put_object(&p, 1, ret, 16, 0x00);
    i2d_ASN1_OBJECT(a->object, &p);
    i2d_ASN1_PRINTABLE(a->value, &p);
    *pp = p;
    return r;
    ;
}
