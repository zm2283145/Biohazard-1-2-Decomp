// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE0F98.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: i2d_X509_CRL_INFO.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE0F98.c. */

#include "http/ssl_records.h"

extern int i2d_ASN1_INTEGER(ASN1_STRING *a, unsigned char **pp);

extern int i2d_ASN1_UTCTIME(ASN1_STRING *a, unsigned char **pp);

extern long ASN1_INTEGER_get(ASN1_STRING *a);

extern void ASN1_put_object(unsigned char **pp, int constructed, int length, int tag, int xclass);

extern int ASN1_object_size(int constructed, int length, int tag);

extern int i2d_X509_ALGOR(X509_ALGOR *a, unsigned char **pp);

extern int i2d_X509_EXTENSION(X509_EXTENSION *a, unsigned char **pp);

extern int i2d_X509_NAME(X509_NAME *a, unsigned char **pp);

extern int i2d_X509_REVOKED(X509_REVOKED *a, unsigned char **pp);

extern int X509_REVOKED_seq_cmp(X509_REVOKED **a, X509_REVOKED **b);

/* @bug: the revoked list is read to sort it before the later tests for a null list. */
// src: PES6 src/overlays/https/func_00BE0F98.c func_00BE0F98
int i2d_X509_CRL_INFO(X509_CRL_INFO *a, unsigned char **pp) {
    int v1 = 0;
    long l = 0;
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == 0) {
        return 0;
    }
    if (a->revoked->num != 0) {
        qsort((char *)a->revoked->data, a->revoked->num, sizeof(X509_REVOKED *),
              (int (*)(const void *, const void *))X509_REVOKED_seq_cmp);
    }
    if ((a->version != 0) && ((l = ASN1_INTEGER_get(a->version)) != 0)) {
        ret += i2d_ASN1_INTEGER(a->version, (void *)0);
    }
    ret += i2d_X509_ALGOR(a->sig_alg, (void *)0);
    ret += i2d_X509_NAME(a->issuer, (void *)0);
    ret += i2d_ASN1_UTCTIME(a->lastUpdate, (void *)0);
    if (a->nextUpdate != 0) {
        ret += i2d_ASN1_UTCTIME(a->nextUpdate, (void *)0);
    }
    if ((a->revoked != 0) && (a->revoked->num != 0)) {
        ret += i2d_ASN1_SET(a->revoked, (void *)0, i2d_X509_REVOKED, 16, 0x00);
    }
    if ((a->extensions != 0) && (a->extensions->num != 0)) {
        v1 = i2d_ASN1_SET(a->extensions, (void *)0, i2d_X509_EXTENSION, 16, 0x00);
        ret += ASN1_object_size(1, v1, 0);
    };
    r = ASN1_object_size(1, ret, 16);
    if (pp == 0) {
        return r;
    }
    p = *pp;
    ASN1_put_object(&p, 1, ret, 16, 0x00);
    if ((a->version != 0) && (l != 0)) {
        i2d_ASN1_INTEGER(a->version, &p);
    }
    i2d_X509_ALGOR(a->sig_alg, &p);
    i2d_X509_NAME(a->issuer, &p);
    i2d_ASN1_UTCTIME(a->lastUpdate, &p);
    if (a->nextUpdate != 0) {
        i2d_ASN1_UTCTIME(a->nextUpdate, &p);
    }
    if ((a->revoked != 0) && (a->revoked->num != 0)) {
        i2d_ASN1_SET(a->revoked, &p, i2d_X509_REVOKED, 16, 0x00);
    }
    if ((a->extensions != 0) && (a->extensions->num != 0)) {
        ASN1_put_object(&p, 1, v1, 0, 0x80);
        i2d_ASN1_SET(a->extensions, &p, i2d_X509_EXTENSION, 16, 0x00);
    };
    *pp = p;
    return r;
}
