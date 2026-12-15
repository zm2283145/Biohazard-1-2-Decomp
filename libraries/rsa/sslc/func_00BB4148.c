// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BB4148.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_DecryptFinal: decrypts the last block and removes its padding, writing the plain bytes.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB4148.c. */

#include "nethttp/sslc/err.h"

typedef struct evp_cipher_st {
    unsigned char reserved_00[4];
    int block_size;
    unsigned char reserved_08[20];
} EVP_CIPHER;

typedef struct evp_cipher_ctx_st {
    EVP_CIPHER *cipher;
    unsigned char reserved_04[4];
    int buf_len;
    unsigned char reserved_0c[64];
    unsigned char buf[8];
    unsigned char reserved_54[8300];
} EVP_CIPHER_CTX;

extern void EVP_EncryptUpdate(EVP_CIPHER_CTX *ctx, unsigned char *out, int *outl, unsigned char *in, int inl);

/* @bug: a final padding byte of 0 passes the checks and the whole block is returned. SSLeay does the same. */
// src: PES6 src/overlays/https/func_00BB4148.c func_00BB4148
int EVP_DecryptFinal(EVP_CIPHER_CTX *ctx, unsigned char *out, int *outl) {
    int i;
    int b;
    int n;
    *outl = 0;
    b = ctx->cipher->block_size;
    if (b > 1) {
        if (ctx->buf_len != b) {
            ERR_put_error(6, 111, 121, (void *)0, 0);
            return 0;
        }
        EVP_EncryptUpdate(ctx, ctx->buf, &n, ctx->buf, 0);
        if (n != b) {
            return 0;
        }
        n = ctx->buf[b - 1];
        if (n > b) {
            ERR_put_error(6, 111, 116, (void *)0, 0);
            return 0;
        }
        for (i = 0; i < n; i++) {
            if (ctx->buf[--b] != n) {
                ERR_put_error(6, 111, 116, (void *)0, 0);
                return 0;
            }
        }

        n = ctx->cipher->block_size - n;
        for (i = 0; i < n; i++) {
            out[i] = ctx->buf[i];
        }

        *outl = n;
    } else {
        *outl = 0;
    }
    return 1;
}
