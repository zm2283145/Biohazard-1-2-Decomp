// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE2EC8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   i2d_X509: DER encoding of a certificate.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE2EC8.c. */

#include "nethttp/sslc/asn1.h"

typedef struct x509_cinf_st X509_CINF;

typedef struct X509_algor_st X509_ALGOR;

typedef struct asn1_string_st ASN1_BIT_STRING;

typedef struct {
    int reserved00;
    X509_CINF *cert_info;
    X509_ALGOR *sig_alg;
    ASN1_BIT_STRING *signature;
} X509;

extern int i2d_X509_CINF(X509_CINF *, unsigned char **);

extern int i2d_X509_ALGOR(X509_ALGOR *, unsigned char **);

extern int i2d_ASN1_BIT_STRING(ASN1_BIT_STRING *, unsigned char **);

// src: PES6 src/overlays/https/func_00BE2EC8.c func_00BE2EC8
int i2d_X509(X509 *a, unsigned char **pp) {
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == ((void *)0)) {
        return 0;
    }
    ret += i2d_X509_CINF(a->cert_info, (void *)0);
    ret += i2d_X509_ALGOR(a->sig_alg, (void *)0);
    ret += i2d_ASN1_BIT_STRING(a->signature, (void *)0);
    r = ASN1_object_size(1, ret, 16);
    if (pp == ((void *)0)) {
        return r;
    }
    p = *pp;
    ASN1_put_object(&p, 1, ret, 16, 0x00);
    i2d_X509_CINF(a->cert_info, &p);
    i2d_X509_ALGOR(a->sig_alg, &p);
    i2d_ASN1_BIT_STRING(a->signature, &p);
    *pp = p;
    return r;
    ;
}
