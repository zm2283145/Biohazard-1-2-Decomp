// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BBAB90_1.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   PEM_read_bio_X509_CRL: reads one PEM certificate revocation list.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBAB90.c. */

typedef struct bio_st BIO;

typedef struct x509_st X509;

extern X509 *d2i_X509_CRL(X509 **a, unsigned char **pp, long length);

extern char D_0071D288[];

#ifndef VERSION_F2
char D_0071D288[] = "X509 CRL";
#endif

#ifdef VERSION_F2
typedef unsigned int u32;
#endif

#ifdef VERSION_F2
char D_0070C288[16] = "X509 CRL";
#endif

// src: PES6 src/overlays/https/func_00BBAB90.c func_00BBAB90
X509 *PEM_read_bio_X509_CRL(BIO *input, X509 **x, int (*cb)()) {
    return (X509 *)PEM_ASN1_read_bio((char *(*)())d2i_X509_CRL, D_0071D288 /* "X509 CRL" */, input, (char **)x, cb);
}
