// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDDE28_1.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: d2i_X509_CRL_bio.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDE28.c. */

typedef struct bio_st BIO;
typedef struct x509_crl_st X509_CRL;

extern X509_CRL *X509_CRL_new(void);
extern X509_CRL *d2i_X509_CRL(X509_CRL **a, unsigned char **pp, long length);
char *ASN1_d2i_bio();

/* Reads a certificate revocation list from a BIO. Named for what it hands to ASN1_d2i_bio: X509_CRL_new and
   d2i_X509_CRL. */
// src: PES6 src/overlays/https/func_00BDDE28.c func_00BDDE28
X509_CRL *d2i_X509_CRL_bio(BIO *bp, X509_CRL **a) {
    return (X509_CRL *)ASN1_d2i_bio((char *(*)())X509_CRL_new, (char *(*)())d2i_X509_CRL, bp, (unsigned char **)a);
}
