// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDDEE8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_digest: a digest of the DER certificate.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDEE8.c. */

#include "nethttp/sslc/stack.h"
#include "nethttp/sslc/asn1.h"

typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;

typedef struct env_md_st {
    int type;
    int pkey_type;
    int md_size;
    void (*init)();
    void (*update)();
    void (*final)();
    int (*sign)();
    int (*verify)();
    int required_pkey_type[5];
    int block_size;
    int ctx_size;
} EVP_MD;

typedef struct X509_name_st {
    STACK *entries;
    int modified;
    BUF_MEM *bytes;
    unsigned long hash;
} X509_NAME;

typedef struct x509_st X509;

extern int i2d_X509(X509 *a, unsigned char **pp);

// src: PES6 src/overlays/https/func_00BDDEE8.c func_00BDDEE8
int X509_digest(X509 *data, EVP_MD *type, unsigned char *md, unsigned int *len) {
    return ASN1_digest((int (*)())i2d_X509, type, (char *)data, md, len);
}
