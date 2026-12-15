// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE02C8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   i2d_X509_CINF: DER encoding of a certificate's signed part, with the optional version, unique identifiers and
   extensions.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE02C8.c. */

#include "http/ssl_records.h"

extern int i2d_ASN1_BIT_STRING(ASN1_STRING *a, unsigned char **pp);

extern int i2d_ASN1_INTEGER(ASN1_STRING *a, unsigned char **pp);

extern void ASN1_put_object(unsigned char **pp, int constructed, int length, int tag, int xclass);

extern int ASN1_object_size(int constructed, int length, int tag);

extern int i2d_X509_ALGOR(X509_ALGOR *a, unsigned char **pp);

extern int i2d_X509_VAL(X509_VAL *a, unsigned char **pp);

extern int i2d_X509_PUBKEY(X509_PUBKEY *a, unsigned char **pp);

extern int i2d_X509_EXTENSION(X509_EXTENSION *a, unsigned char **pp);

extern int i2d_X509_NAME(X509_NAME *a, unsigned char **pp);

// src: PES6 src/overlays/https/func_00BE02C8.c func_00BE02C8
int i2d_X509_CINF(X509_CINF *a, unsigned char **pp) {
    int v1 = 0;
    int v2 = 0;
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == 0) {
        return 0;
    }
    if (a->version != 0) {
        v1 = i2d_ASN1_INTEGER(a->version, (void *)0);
        ret += ASN1_object_size(1, v1, 0);
    };
    ret += i2d_ASN1_INTEGER(a->serialNumber, (void *)0);
    ret += i2d_X509_ALGOR(a->signature, (void *)0);
    ret += i2d_X509_NAME(a->issuer, (void *)0);
    ret += i2d_X509_VAL(a->validity, (void *)0);
    ret += i2d_X509_NAME(a->subject, (void *)0);
    ret += i2d_X509_PUBKEY(a->key, (void *)0);
    if (a->issuerUID != 0) {
        ret += i2d_ASN1_BIT_STRING(a->issuerUID, (void *)0);
    }
    if (a->subjectUID != 0) {
        ret += i2d_ASN1_BIT_STRING(a->subjectUID, (void *)0);
    }
    if ((a->extensions != 0) && (a->extensions->num != 0)) {
        v2 = i2d_ASN1_SET(a->extensions, (void *)0, i2d_X509_EXTENSION, 16, 0x00);
        ret += ASN1_object_size(1, v2, 3);
    };
    r = ASN1_object_size(1, ret, 16);
    if (pp == 0) {
        return r;
    }
    p = *pp;
    ASN1_put_object(&p, 1, ret, 16, 0x00);
    if (a->version != 0) {
        ASN1_put_object(&p, 1, v1, 0, 0x80);
        i2d_ASN1_INTEGER(a->version, &p);
    };
    i2d_ASN1_INTEGER(a->serialNumber, &p);
    i2d_X509_ALGOR(a->signature, &p);
    i2d_X509_NAME(a->issuer, &p);
    i2d_X509_VAL(a->validity, &p);
    i2d_X509_NAME(a->subject, &p);
    i2d_X509_PUBKEY(a->key, &p);
    if (a->issuerUID != 0) {
        unsigned char *q = p;
        i2d_ASN1_BIT_STRING(a->issuerUID, &p);
        *q = (0x80 | 1) | ((*q) & 0x20);
    };
    if (a->subjectUID != 0) {
        unsigned char *q = p;
        i2d_ASN1_BIT_STRING(a->subjectUID, &p);
        *q = (0x80 | 2) | ((*q) & 0x20);
    };
    if ((a->extensions != 0) && (a->extensions->num != 0)) {
        ASN1_put_object(&p, 1, v2, 3, 0x80);
        i2d_ASN1_SET(a->extensions, &p, i2d_X509_EXTENSION, 16, 0x00);
    };
    *pp = p;
    return r;
}
