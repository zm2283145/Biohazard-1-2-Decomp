// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BD73A8.c */
/* netdnas: picks the cipher and the digest for an SSL cipher suite from the bits of its algorithm word. Returns 1 when
   both are found. SSL-C 2.1.0, the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD73A8.c. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define D_00758A80 f2_D_00744880
#define func_006E2E58 func_006D2590
#define D_00758A60 f2_D_00744860
#endif


typedef struct env_md_st EVP_MD;
typedef struct evp_cipher_st EVP_CIPHER;

/* the layout this binary uses: algorithms is at 0x10, where the SSLeay 0.9.1b header has it at 0xC */
typedef struct ssl_cipher_st {
    unsigned char unk00[0x10]; /* 0x00 */
    unsigned long algorithms;  /* 0x10 */
    unsigned char unk18[0x10]; /* 0x18 */
} SSL_CIPHER;

extern EVP_CIPHER *func_006E2E58(void); /* likely EVP_enc_null */
extern EVP_CIPHER *D_00758A60[7];       /* ciphers by index; filled in at run time */
extern EVP_MD *D_00758A80[2];           /* digests by index; filled in at run time */

/* The two range checks let one index past each table through; the switches never produce it. */
/* likely: ssl_cipher_get_evp (high; SSLeay's ssl_ciph.c function: same algorithm masks and null-cipher case) */
// src: PES6 src/overlays/https/func_00BD73A8.c func_00BD73A8
int func_00706FC0(SSL_CIPHER *c, EVP_CIPHER **enc, EVP_MD **md) {
    int i;
    if (c == 0) {
        return 0;
    }
    switch (c->algorithms & 0x0001Fc00L) {
    case 0x00000400L:
        i = 0;
        break;

    case 0x00000800L:
        i = 1;
        break;

    case 0x00001000L:
        i = 2;
        break;

    case 0x00002000L:
        i = 3;
        break;

    case 0x00004000L:
        i = 4;
        break;

    case 0x00010000L:
        i = 6;
        break;

    default:
        i = -1;
        break;
    }

    if ((i < 0) || (i > 7)) {
        *enc = 0;
    } else {
        if (i == 6) {
            *enc = func_006E2E58();
        } else {
            *enc = D_00758A60[i];
        }
    }
    switch (c->algorithms & 0x00060000L) {
    case 0x00020000L:
        i = 0;
        break;

    case 0x00040000L:
        i = 1;
        break;

    default:
        i = -1;
        break;
    }

    if ((i < 0) || (i > 2)) {
        *md = 0;
    } else {
        *md = D_00758A80[i];
    }
    if (((*enc) != 0) && ((*md) != 0)) {
        return 1;
    } else {
        return 0;
    }
}
