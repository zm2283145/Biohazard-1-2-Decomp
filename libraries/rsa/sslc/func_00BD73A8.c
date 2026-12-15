// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BD73A8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl_cipher_get_evp: the cipher and digest a cipher suite's algorithm bits select; 0 unless both exist.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD73A8.c. */

typedef struct env_md_st EVP_MD;

typedef struct evp_cipher_st EVP_CIPHER;

extern EVP_CIPHER *EVP_enc_null(void);

typedef struct ssl_cipher_st {
    unsigned char reserved_00[16];
    unsigned long algorithms;
    unsigned char reserved_18[16];
} SSL_CIPHER;

extern EVP_CIPHER *ssl_cipher_methods[7];

extern EVP_MD *ssl_digest_methods[2];

// src: PES6 src/overlays/https/func_00BD73A8.c func_00BD73A8
int ssl_cipher_get_evp(SSL_CIPHER *c, EVP_CIPHER **enc, EVP_MD **md) {
    int i;
    if (c == ((void *)0)) {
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
        break;

    default:
        i = -1;
        break;
    }

    if ((i < 0) || (i > 7)) {
        *enc = (void *)0;
    } else {
        if (i == 6) {
            *enc = EVP_enc_null();
        } else {
            *enc = ssl_cipher_methods[i];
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
        *md = (void *)0;
    } else {
        *md = ssl_digest_methods[i];
    }
    if (((*enc) != ((void *)0)) && ((*md) != ((void *)0))) {
        return 1;
    } else {
        return 0;
    }
}
