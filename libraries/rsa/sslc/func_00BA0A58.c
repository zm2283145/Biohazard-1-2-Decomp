// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA0A58.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_TYPE_new.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA0A58.c. */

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

// src: PES6 src/overlays/https/func_00BA0A58.c func_00BA0A58
ASN1_TYPE *ASN1_TYPE_new() {
    ASN1_TYPE *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (ASN1_TYPE *)R_malloc(sizeof(ASN1_TYPE))) == ((void *)0)) {
        c.line = 214;
        goto err2;
    };
    ret->type = -1;
    ret->value.ptr = (void *)0;
    return ret;
err2:
    ERR_put_error(13, 119, 1 | 32, (void *)0, 0);

    return (void *)0;
}
