// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD56E8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   rsa_sign_ASN1_OCTET_STRING_cb: signs data wrapped as a DER OCTET STRING with the private key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD56E8.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

extern void *memset(void *, int, size_t);

typedef struct rsa_st RSA;

extern int RSA_size(RSA *);

extern int RSA_private_encrypt(int flen, unsigned char *from, unsigned char *to, RSA *rsa, int padding);

extern int i2d_ASN1_OCTET_STRING(ASN1_STRING *a, unsigned char **pp);

// src: PES6 src/overlays/https/func_00BD56E8.c func_00BD56E8
int rsa_sign_ASN1_OCTET_STRING_cb(int type, unsigned char *m, unsigned int m_len, unsigned char *sigret,
                                  unsigned int *siglen, RSA *rsa) {
    ASN1_STRING sig;
    int i;
    int j;
    int ret = 0;
    unsigned char *p;
    unsigned char *s;
    sig.type = 4;
    sig.length = m_len;
    sig.data = m;
    i = i2d_ASN1_OCTET_STRING(&sig, 0);
    j = RSA_size(rsa);
    if ((i - 1) > j) {
        ERR_put_error(4, 128, 111, 0, 0);
        return 0;
    }
    s = (unsigned char *)R_malloc(((unsigned int)j) + 1);
    if (s == 0) {
        ERR_put_error(4, 128, 1 | 32, 0, 0);
        return 0;
    }
    p = s;
    i2d_ASN1_OCTET_STRING(&sig, &p);
    i = RSA_private_encrypt(i, s, sigret, rsa, 1);
    if (i > 0) {
        *siglen = i;
        ret = 1;
    }
    memset(s, 0, ((unsigned int)j) + 1);
    R_free((char *)s);
    return ret;
}
