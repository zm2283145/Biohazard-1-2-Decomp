// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB7608.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   MD5: one-shot MD5, into md or a static buffer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7608.c. */

extern unsigned char D_00720710[16];

typedef unsigned int size_t;

extern void *memset(void *, int, size_t);

typedef struct MD5state_st {
    unsigned int A;
    unsigned int B;
    unsigned int C;
    unsigned int D;
    unsigned int Nl;
    unsigned int Nh;
    unsigned int data[16];
    int num;
} MD5_CTX;

extern void MD5_Init(MD5_CTX *c);

extern void MD5_Update(MD5_CTX *c, unsigned char *data, unsigned int len);

extern void MD5_Final(unsigned char *md, MD5_CTX *c);

// src: PES6 src/overlays/https/func_00BB7608.c func_00BB7608
unsigned char *MD5(unsigned char *d, unsigned int n, unsigned char *md) {
    MD5_CTX c;
    if (md == 0) {
        md = D_00720710;
    }
    MD5_Init(&c);
    MD5_Update(&c, d, n);
    MD5_Final(md, &c);
    memset(&c, 0, sizeof(c));
    return md;
}
