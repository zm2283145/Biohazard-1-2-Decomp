// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD5818.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   rsa_verify_ASN1_OCTET_STRING_cb: checks a signature over a DER OCTET STRING with the public key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD5818.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
int memcmp_call(const void *, const void *, size_t) __asm__("memcmp");

extern int memcmp_call(const void *, const void *, size_t);

extern void *memset(void *, int, size_t);

typedef struct rsa_st RSA;

extern int RSA_size(RSA *);

extern int RSA_public_decrypt(int flen, unsigned char *from, unsigned char *to, RSA *rsa, int padding);

typedef struct asn1_string_st {
    int length;
    unsigned char reserved_04[4];
    unsigned char *data;
    unsigned char reserved_0c[12];
} ASN1_STRING;

extern void ASN1_STRING_free(ASN1_STRING *a);

extern ASN1_STRING *d2i_ASN1_OCTET_STRING(ASN1_STRING **a, unsigned char **pp, long length);

/* @bug: when the allocation fails the error path wipes and frees the null buffer. SSLeay does the same. */
// src: PES6 src/overlays/https/func_00BD5818.c func_00BD5818
int rsa_verify_ASN1_OCTET_STRING_cb(int dtype, unsigned char *m, unsigned int m_len, unsigned char *sigbuf,
                                    unsigned int siglen, RSA *rsa) {
    int i;
    int ret = 0;
    unsigned char *p;
    unsigned char *s;
    ASN1_STRING *sig = (void *)0;
    if (siglen != ((unsigned int)RSA_size(rsa))) {
        ERR_put_error(4, 129, 117, (void *)0, 0);
        return 0;
    }
    s = (unsigned char *)R_malloc((unsigned int)siglen);
    if (s == ((void *)0)) {
        ERR_put_error(4, 129, 1 | 32, (void *)0, 0);
        goto err;
    }
    i = RSA_public_decrypt((int)siglen, sigbuf, s, rsa, 1);
    if (i <= 0) {
        goto err;
    }
    p = s;
    sig = d2i_ASN1_OCTET_STRING((void *)0, &p, (long)i);
    if (sig == ((void *)0)) {
        goto err;
    }
    if ((((unsigned int)sig->length) != m_len) || (memcmp_call(m, sig->data, m_len) != 0)) {
        ERR_put_error(4, 129, 103, (void *)0, 0);
    } else {
        ret = 1;
    }
err:
    if (sig != ((void *)0)) {
        ASN1_STRING_free((ASN1_STRING *)sig);
    }

    memset(s, 0, (unsigned int)siglen);
    R_free((char *)s);
    return ret;
}
