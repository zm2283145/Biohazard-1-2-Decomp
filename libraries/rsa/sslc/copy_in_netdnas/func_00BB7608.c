// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BB7608.c */
/* netdnas: the one-call MD5 of a buffer; writes the digest to md, or to a static buffer when md is null, and clears the
   working state. RCOM 1.1.0, the crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7608.c. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006E6DB0 func_006D64E8
#define func_006E6E00 func_006D6538
#define func_006E7340 f2_func_006D6A78
#define D_007EB018 f2_D_007C0E18
#endif


/* the layout this binary uses: 32-bit words, where the SSLeay 0.9.1b header's MD5_CTX has long ones */
typedef struct MD5state_st {
    unsigned int A; /* 0x00 */
    unsigned int B; /* 0x04 */
    unsigned int C; /* 0x08 */
    unsigned int D; /* 0x0C */
    unsigned int Nl; /* 0x10 */
    unsigned int Nh; /* 0x14 */
    unsigned int data[16]; /* 0x18 */
    int num; /* 0x58 */
} MD5_CTX; /* 0x5C */

typedef unsigned int size_t;

extern unsigned char D_007EB018[16]; /* the static digest */
extern void func_006E6DB0(MD5_CTX *c); /* likely MD5_Init */
extern void func_006E6E00(MD5_CTX *c, unsigned char *data, unsigned int len); /* likely MD5_Update */
extern void func_006E7340(unsigned char *md, MD5_CTX *c); /* likely MD5_Final */
extern void *memset(void *to, int value, size_t length);

/* likely: MD5 (high; SSLeay's md5_one.c function: init, update, final into a static buffer by default) */
// src: PES6 src/overlays/https/func_00BB7608.c func_00BB7608
unsigned char *func_006E75F8(unsigned char *d, unsigned int n, unsigned char *md) {
    MD5_CTX c;
    if (md == 0) {
        md = D_007EB018;
    }
    func_006E6DB0(&c);
    func_006E6E00(&c, d, n);
    func_006E7340(md, &c);
    memset(&c, 0, sizeof(c));
    return md;
}
