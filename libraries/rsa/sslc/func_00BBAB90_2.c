// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BBAB90_2.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   PEM_read_bio_PrivateKey: reads one PEM private key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBAB90.c. */

typedef struct bio_st BIO;

typedef struct x509_st X509;

extern X509 *d2i_PrivateKey(X509 **a, unsigned char **pp, long length);

extern char D_0071D298[];

#ifndef VERSION_F2
char D_0071D298[] = "PRIVATE KEY";
#endif

#ifdef VERSION_F2
typedef unsigned int u32;
#endif

#ifdef VERSION_F2
char D_0070C298[16] = "PRIVATE KEY";
#endif

// src: PES6 src/overlays/https/func_00BBAB90.c func_00BBAB90
X509 *PEM_read_bio_PrivateKey(BIO *input, X509 **x, int (*cb)()) {
    return (X509 *)PEM_ASN1_read_bio((char *(*)())d2i_PrivateKey, D_0071D298 /* "PRIVATE KEY" */, input, (char **)x,
                                     cb);
}
