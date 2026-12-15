// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BE1A28.c */
/* netdnas: allocates an empty to-be-signed part of a certificate revocation list. SSL-C 2.1.0, the overlay's SSL
   library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1A28.c. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006E3848 func_006D2F80
#define D_00710B90 func_007002C8
#define func_006CFFC0 func_006BF6F8
#define func_006D08D8 func_006C0010
#define func_006F09F0 func_006E0128
#define func_0070F0D0 func_006FE808
#define func_00709688 func_006F8DC0
#endif

#include "ssl/netdnas_sslc.h"

extern ASN1_STRING *func_006CFFC0(int type);                /* likely ASN1_STRING_type_new; 0x17 is UTCTime */
extern X509_ALGOR *func_0070F0D0(void);                     /* likely X509_ALGOR_new */
extern int D_00710B90(X509_REVOKED **a, X509_REVOKED **b);  /* orders revoked entries */

/* @bug: when a later allocation fails, the object and the members made so far are not freed. */
/* likely: X509_CRL_INFO_new (high; SSLeay's x_crl.c function; the error is ASN.1 library 0xD, function 0xCD) */
// src: PES6 src/overlays/https/func_00BE1A28.c func_00BE1A28
X509_CRL_INFO *func_007108E0() {
    X509_CRL_INFO *ret = NULL;
    ASN1_CTX c;
    if ((ret = (X509_CRL_INFO *)func_006F09F0(sizeof(X509_CRL_INFO))) == NULL) {
        c.line = 218;
        goto err2;
    }
    ret->version = NULL;
    if ((ret->sig_alg = func_0070F0D0()) == NULL) {
        return NULL;
    }
    if ((ret->issuer = func_006D08D8()) == NULL) {
        return NULL;
    }
    if ((ret->lastUpdate = (ASN1_STRING *)func_006CFFC0(23)) == NULL) {
        return NULL;
    }
    ret->nextUpdate = NULL;
    if ((ret->revoked = func_00709688(NULL)) == NULL) {
        return NULL;
    }
    if ((ret->extensions = func_00709688(NULL)) == NULL) {
        return NULL;
    }
    ret->revoked->comp = (int (*)())D_00710B90;
    return ret;
err2:
    func_006E3848(13, 205, 1 | 32, NULL, 0);

    return NULL;
}
