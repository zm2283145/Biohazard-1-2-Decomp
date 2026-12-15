// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB25E0_2.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_NAME_dup: copies a certificate name by encoding and decoding it (ASN1_dup).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/X509_NAME_ENTRY_dup.c. */

typedef struct X509_name_st X509_NAME;

extern int i2d_X509_NAME(X509_NAME *a, unsigned char **pp);

extern X509_NAME *d2i_X509_NAME(X509_NAME **a, unsigned char **pp, long length);

// src: PES6 src/overlays/https/X509_NAME_ENTRY_dup.c X509_NAME_ENTRY_dup
X509_NAME *X509_NAME_dup(X509_NAME *name) {
    return (X509_NAME *)ASN1_dup((int (*)())i2d_X509_NAME, (char *(*)())d2i_X509_NAME, (char *)name);
}
