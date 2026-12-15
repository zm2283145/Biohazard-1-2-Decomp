// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9FF40.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_NAME_new.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9FF40.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

typedef struct buf_mem_st BUF_MEM;

extern BUF_MEM *BUF_MEM_new(void);

typedef struct stack_st_X509_NAME_ENTRY STACK_X509_NAME_ENTRY;

typedef struct X509_name_st {
    int reserved00;
    STACK_X509_NAME_ENTRY *entries;
    int modified;
    BUF_MEM *bytes;
    unsigned char reserved_0010[8];
} X509_NAME;

/* @bug: when BUF_MEM_new fails, the name and its stack are never freed. */
// src: PES6 src/overlays/https/func_00B9FF40.c func_00B9FF40
X509_NAME *X509_NAME_new(void) {
    X509_NAME *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_NAME *)R_malloc(sizeof(X509_NAME))) == ((void *)0)) {
        c.line = 219;
        goto err2;
    }

    ret->reserved00 = 0;
    if ((ret->entries = sk_new((void *)0)) == ((void *)0)) {
        c.line = 222;
        goto err2;
    }
    if ((ret->bytes = BUF_MEM_new()) == ((void *)0)) {
        return (void *)0;
    }
    ret->modified = 1;
    return ret;
err2:
    ERR_put_error(13, 212, 1 | 32, (void *)0, 0);

    return (void *)0;
}
