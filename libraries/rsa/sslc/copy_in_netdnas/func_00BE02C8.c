// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BE02C8.c */
/* netdnas: DER-encodes the to-be-signed part of an X.509 certificate; with pp null only the length is computed. SSL-C
   2.1.0, the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE02C8.c. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006CFCE0 func_006BF418
#define func_006CD698 func_006BCDD0
#define func_006CE6F8 func_006BDE30
#define func_006CFB38 func_006BF270
#define func_006D03D8 func_006BFB10
#define func_006D0AD8 func_006C0210
#define func_0070EE08 func_006FE540
#define func_00711010 func_00700748
#define func_00711A28 func_00701160
#define D_00710BD0 func_00700308
#endif

#include "ssl/netdnas_sslc.h"

typedef struct x509_cinf_st {
    ASN1_STRING *version;      /* 0x00 */
    ASN1_STRING *serialNumber; /* 0x04 */
    X509_ALGOR *signature;     /* 0x08 */
    X509_NAME *issuer;         /* 0x0C */
    X509_VAL *validity;        /* 0x10 */
    X509_NAME *subject;        /* 0x14 */
    X509_PUBKEY *key;          /* 0x18 */
    ASN1_STRING *issuerUID;    /* 0x1C */
    ASN1_STRING *subjectUID;   /* 0x20 */
    STACK *extensions;         /* 0x24 */
} X509_CINF;

extern int func_006CD698(ASN1_STRING *a, unsigned char **pp);  /* likely i2d_ASN1_BIT_STRING */
extern int func_00711010(X509_PUBKEY *a, unsigned char **pp);  /* likely i2d_X509_PUBKEY */
extern int func_00711A28(X509_VAL *a, unsigned char **pp);     /* likely i2d_X509_VAL */

/* likely: i2d_X509_CINF (high; SSLeay's x_cinf.c function: same member order and implicit and explicit tags) */
// src: PES6 src/overlays/https/func_00BE02C8.c func_00BE02C8
int func_0070F180(X509_CINF *a, unsigned char **pp) {
    int v1 = 0;
    int v2 = 0;
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == 0) {
        return 0;
    }
    if (a->version != 0) {
        v1 = func_006CE6F8(a->version, NULL);
        ret += func_006CFCE0(1, v1, 0);
    }
    ret += func_006CE6F8(a->serialNumber, NULL);
    ret += func_0070EE08(a->signature, NULL);
    ret += func_006D03D8(a->issuer, NULL);
    ret += func_00711A28(a->validity, NULL);
    ret += func_006D03D8(a->subject, NULL);
    ret += func_00711010(a->key, NULL);
    if (a->issuerUID != 0) {
        ret += func_006CD698(a->issuerUID, NULL);
    }
    if (a->subjectUID != 0) {
        ret += func_006CD698(a->subjectUID, NULL);
    }
    if ((a->extensions != 0) && (a->extensions->num != 0)) {
        v2 = func_006D0AD8(a->extensions, NULL, D_00710BD0, 16, 0x00);
        ret += func_006CFCE0(1, v2, 3);
    }
    r = func_006CFCE0(1, ret, 16);
    if (pp == 0) {
        return r;
    }
    p = *pp;
    func_006CFB38(&p, 1, ret, 16, 0x00);
    if (a->version != 0) {
        func_006CFB38(&p, 1, v1, 0, 0x80);
        func_006CE6F8(a->version, &p);
    }
    func_006CE6F8(a->serialNumber, &p);
    func_0070EE08(a->signature, &p);
    func_006D03D8(a->issuer, &p);
    func_00711A28(a->validity, &p);
    func_006D03D8(a->subject, &p);
    func_00711010(a->key, &p);
    if (a->issuerUID != 0) {
        unsigned char *q = p;
        func_006CD698(a->issuerUID, &p);
        *q = (0x80 | 1) | ((*q) & 0x20);
    }
    if (a->subjectUID != 0) {
        unsigned char *q = p;
        func_006CD698(a->subjectUID, &p);
        *q = (0x80 | 2) | ((*q) & 0x20);
    }
    if ((a->extensions != 0) && (a->extensions->num != 0)) {
        func_006CFB38(&p, 1, v2, 3, 0x80);
        func_006D0AD8(a->extensions, &p, D_00710BD0, 16, 0x00);
    }
    *pp = p;
    return r;
}
