// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BD6E38.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   rsa_sign_cb: SSLeay's RSA_sign: wraps the digest and its algorithm in a DER DigestInfo and signs it with the
   private key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD6E38.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

extern void *memset(void *, int, size_t);

typedef struct rsa_st RSA;

extern int RSA_size(RSA *);

extern int RSA_private_encrypt(int flen, unsigned char *from, unsigned char *to, RSA *rsa, int padding);

typedef struct asn1_object_st {
    unsigned char reserved_00[12];
    int length;
    unsigned char reserved_10[8];
} ASN1_OBJECT;

typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
    long flags;
} ASN1_STRING;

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

extern ASN1_OBJECT *OBJ_nid2obj(int n);

typedef struct X509_algor_st {
    ASN1_OBJECT *algorithm;
    ASN1_TYPE *parameter;
} X509_ALGOR;

typedef struct X509_sig_st {
    X509_ALGOR *algor;
    ASN1_STRING *digest;
} X509_SIG;

extern int i2d_X509_SIG(X509_SIG *a, unsigned char **pp);

// src: PES6 src/overlays/https/func_00BD6E38.c func_00BD6E38
int rsa_sign_cb(int type, unsigned char *m, unsigned int m_len, unsigned char *sigret, unsigned int *siglen, RSA *rsa) {
    X509_SIG sig;
    ASN1_TYPE parameter;
    int i;
    int j;
    int ret = 1;
    unsigned char *p;
    unsigned char *s;
    X509_ALGOR algor;
    ASN1_STRING digest;
    sig.algor = &algor;
    sig.algor->algorithm = OBJ_nid2obj(type);
    if (sig.algor->algorithm == ((void *)0)) {
        ERR_put_error(4, 126, 120, (void *)0, 0);
        return 0;
    }
    if (sig.algor->algorithm->length == 0) {
        ERR_put_error(4, 126, 119, (void *)0, 0);
        return 0;
    }
    parameter.type = 5;
    parameter.value.ptr = (void *)0;
    sig.algor->parameter = &parameter;
    sig.digest = &digest;
    sig.digest->data = m;
    sig.digest->length = m_len;
    i = i2d_X509_SIG(&sig, (void *)0);
    j = RSA_size(rsa);
    if ((i - 1) > j) {
        ERR_put_error(4, 126, 111, (void *)0, 0);
        return 0;
    }
    s = (unsigned char *)R_malloc(((unsigned int)j) + 1);
    if (s == ((void *)0)) {
        ERR_put_error(4, 126, 1 | 32, (void *)0, 0);
        return 0;
    }
    p = s;
    i2d_X509_SIG(&sig, &p);
    i = RSA_private_encrypt(i, s, sigret, rsa, 1);
    if (i <= 0) {
        ret = 0;
    } else {
        *siglen = i;
    }
    memset(s, 0, ((unsigned int)j) + 1);
    R_free((char *)s);
    return ret;
}
