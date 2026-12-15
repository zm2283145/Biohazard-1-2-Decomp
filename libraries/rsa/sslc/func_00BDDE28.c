// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDDE28.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: d2i_X509_bio.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDE28.c. */

typedef struct bio_st BIO;
typedef struct x509_st X509;

extern X509 *X509_new(void);
extern X509 *d2i_X509(X509 **a, unsigned char **pp, long length);
char *ASN1_d2i_bio();

/* Reads a certificate from a BIO. Named for what it hands to ASN1_d2i_bio: X509_new and d2i_X509. */
// src: PES6 src/overlays/https/func_00BDDE28.c func_00BDDE28
X509 *d2i_X509_bio(BIO *bp, X509 **a) {
    return (X509 *)ASN1_d2i_bio((char *(*)())X509_new, (char *(*)())d2i_X509, bp, (unsigned char **)a);
}
