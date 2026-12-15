// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE2AA8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_SIG_new: allocates a DigestInfo.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE2AA8.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

typedef struct asn1_type_st {
    int type;
    union {
        char *ptr;
        ASN1_STRING *asn1_string;
        ASN1_OBJECT *object;
        ASN1_STRING *integer;
        ASN1_STRING *bit_string;
        ASN1_STRING *octet_string;
        ASN1_STRING *printablestring;
        ASN1_STRING *t61string;
        ASN1_STRING *ia5string;
        ASN1_STRING *generalstring;
        ASN1_STRING *bmpstring;
        ASN1_STRING *universalstring;
        ASN1_STRING *utctime;
        ASN1_STRING *generalizedtime;
        ASN1_STRING *set;
        ASN1_STRING *sequence;
    } value;
} ASN1_TYPE;

extern ASN1_STRING *ASN1_STRING_type_new(int type);

typedef struct X509_algor_st {
    ASN1_OBJECT *algorithm;
    ASN1_TYPE *parameter;
} X509_ALGOR;

typedef struct X509_sig_st {
    X509_ALGOR *algor;
    ASN1_STRING *digest;
} X509_SIG;

extern X509_ALGOR *X509_ALGOR_new(void);

// src: PES6 src/overlays/https/func_00BE2AA8.c func_00BE2AA8
X509_SIG *X509_SIG_new() {
    X509_SIG *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_SIG *)R_malloc(sizeof(X509_SIG))) == ((void *)0)) {
        c.line = 55;
        goto err2;
    };
    if ((ret->algor = X509_ALGOR_new()) == ((void *)0)) {
        return (void *)0;
    }
    if ((ret->digest = (ASN1_STRING *)ASN1_STRING_type_new(4)) == ((void *)0)) {
        return (void *)0;
    }
    return ret;
err2:
    ERR_put_error(13, 219, 1 | 32, (void *)0, 0);

    return (void *)0;
}
