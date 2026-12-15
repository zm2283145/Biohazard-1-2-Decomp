// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE19A8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_REVOKED_new: allocates a revoked-certificate entry.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE19A8.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/stack.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

extern ASN1_STRING *ASN1_STRING_type_new(int type);

typedef struct X509_revoked_st {
    ASN1_STRING *serialNumber;
    ASN1_STRING *revocationDate;
    STACK *extensions;
    int sequence;
} X509_REVOKED;

// src: PES6 src/overlays/https/func_00BE19A8.c func_00BE19A8
X509_REVOKED *X509_REVOKED_new() {
    X509_REVOKED *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_REVOKED *)R_malloc(sizeof(X509_REVOKED))) == ((void *)0)) {
        c.line = 205;
        goto err2;
    };
    if ((ret->serialNumber = (ASN1_STRING *)ASN1_STRING_type_new(2)) == ((void *)0)) {
        return (void *)0;
    }
    if ((ret->revocationDate = (ASN1_STRING *)ASN1_STRING_type_new(23)) == ((void *)0)) {
        return (void *)0;
    }
    ret->extensions = (void *)0;
    return ret;
err2:
    ERR_put_error(13, 218, 1 | 32, (void *)0, 0);

    return (void *)0;
}
