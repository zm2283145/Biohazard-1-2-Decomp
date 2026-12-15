// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDCCF0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_NAME_hash: the first four bytes of the MD5 of the DER name, as a little-endian word.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDCCF0.c. */

#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

extern unsigned char *MD5(unsigned char *d, unsigned long n, unsigned char *md);

typedef struct X509_name_st X509_NAME;

extern int i2d_X509_NAME(X509_NAME *a, unsigned char **pp);

// src: PES6 src/overlays/https/func_00BDCCF0.c func_00BDCCF0
unsigned long X509_NAME_hash(X509_NAME *x) {
    unsigned long ret = 0;
    unsigned char md[16];
    unsigned char str[256];
    unsigned char *p;
    unsigned char *pp;
    int i;
    i = i2d_X509_NAME(x, 0);
    if (i > ((int)(sizeof(str)))) {
        p = R_malloc(i);
    } else {
        p = str;
    }
    pp = p;
    i2d_X509_NAME(x, &pp);
    MD5((unsigned char *)p, i, &md[0]);
    if (p != str) {
        R_free((char *)p);
    }
    ret = (((((unsigned long)md[0]) | (((unsigned long)md[1]) << 8L)) | (((unsigned long)md[2]) << 16L)) |
           (((unsigned long)md[3]) << 24L)) &
          0xffffffffL;
    return ret;
}
