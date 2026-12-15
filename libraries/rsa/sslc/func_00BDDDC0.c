// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDDDC0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_verify: checks a certificate's signature over its signed part with a public key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDDC0.c. */

typedef struct asn1_string_st ASN1_STRING;

typedef struct evp_pkey_st EVP_PKEY;

typedef struct X509_algor_st X509_ALGOR;

typedef struct x509_cinf_st X509_CINF;

typedef struct x509_st {
    unsigned char reserved_00[4];
    X509_CINF *cert_info;
    X509_ALGOR *sig_alg;
    ASN1_STRING *signature;
    unsigned char reserved_10[8];
} X509;

extern int i2d_X509_CINF(X509_CINF *a, unsigned char **pp);

// src: PES6 src/overlays/https/func_00BDDDC0.c func_00BDDDC0
int X509_verify(X509 *a, EVP_PKEY *r) {
    return ASN1_verify((int (*)())i2d_X509_CINF, a->sig_alg, a->signature, (char *)a->cert_info, r);
}
