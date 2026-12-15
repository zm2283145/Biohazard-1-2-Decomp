// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BE0F98.c */
/* netdnas: DER-encodes the to-be-signed part of a certificate revocation list, sorting the revoked entries first; with
   pp null only the length is computed. SSL-C 2.1.0, the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE0F98.c. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define D_00710BB8 func_007002F0
#define func_006CEAE0 func_006BE218
#define D_0070FB18 func_006FF250
#define D_00710BD0 func_00700308
#define func_006CE6F8 func_006BDE30
#define func_006CF560 func_006BEC98
#define func_006CFB38 func_006BF270
#define func_006CFCE0 func_006BF418
#define func_006D03D8 func_006BFB10
#define func_0070EE08 func_006FE540
#define func_006D0AD8 func_006C0210
#endif

#include "ssl/netdnas_sslc.h"

extern void qsort(void *base, size_t count, size_t size, int (*compare)(const void *, const void *));
extern long func_006CEAE0(ASN1_STRING *a);                               /* likely ASN1_INTEGER_get */
extern int func_006CF560(ASN1_STRING *a, unsigned char **pp);            /* likely i2d_ASN1_UTCTIME */
extern int D_0070FB18(X509_REVOKED *a, unsigned char **pp);              /* likely i2d_X509_REVOKED */
extern int D_00710BB8(X509_REVOKED **a, X509_REVOKED **b);               /* orders revoked entries */

/* @bug: a->revoked is read for the sort before the later code checks it for null. */
/* likely: i2d_X509_CRL_INFO (high; SSLeay's x_crl.c function: same member order, sort and tags) */
// src: PES6 src/overlays/https/func_00BE0F98.c func_00BE0F98
int func_0070FE50(X509_CRL_INFO *a, unsigned char **pp) {
    int v1 = 0;
    long l = 0;
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == 0) {
        return 0;
    }
    if (a->revoked->num != 0) {
        qsort(a->revoked->data, a->revoked->num, sizeof(X509_REVOKED *),
              (int (*)(const void *, const void *))D_00710BB8);
    }
    if ((a->version != 0) && ((l = func_006CEAE0(a->version)) != 0)) {
        ret += func_006CE6F8(a->version, NULL);
    }
    ret += func_0070EE08(a->sig_alg, NULL);
    ret += func_006D03D8(a->issuer, NULL);
    ret += func_006CF560(a->lastUpdate, NULL);
    if (a->nextUpdate != 0) {
        ret += func_006CF560(a->nextUpdate, NULL);
    }
    if ((a->revoked != 0) && (a->revoked->num != 0)) {
        ret += func_006D0AD8(a->revoked, NULL, D_0070FB18, 16, 0x00);
    }
    if ((a->extensions != 0) && (a->extensions->num != 0)) {
        v1 = func_006D0AD8(a->extensions, NULL, D_00710BD0, 16, 0x00);
        ret += func_006CFCE0(1, v1, 0);
    }
    r = func_006CFCE0(1, ret, 16);
    if (pp == 0) {
        return r;
    }
    p = *pp;
    func_006CFB38(&p, 1, ret, 16, 0x00);
    if ((a->version != 0) && (l != 0)) {
        func_006CE6F8(a->version, &p);
    }
    func_0070EE08(a->sig_alg, &p);
    func_006D03D8(a->issuer, &p);
    func_006CF560(a->lastUpdate, &p);
    if (a->nextUpdate != 0) {
        func_006CF560(a->nextUpdate, &p);
    }
    if ((a->revoked != 0) && (a->revoked->num != 0)) {
        func_006D0AD8(a->revoked, &p, D_0070FB18, 16, 0x00);
    }
    if ((a->extensions != 0) && (a->extensions->num != 0)) {
        func_006CFB38(&p, 1, v1, 0, 0x80);
        func_006D0AD8(a->extensions, &p, D_00710BD0, 16, 0x00);
    }
    *pp = p;
    return r;
}
