// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > evp > evp_encrypt_update.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (evp_encrypt_update.c). EVP_CIPHER_CTX_set_cipher and
   EVP_EncryptUpdate of SSL-C, not in SSLeay 0.9.0b. */

/* crypto/evp/evp_enc2.c */
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "nethttp/sslc-2.1.0/crypto/evp/evp.h"

/* match: the cipher's result is not used */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/evp_encrypt_update.c EVP_EncryptUpdate
void EVP_EncryptUpdate(ctx, out, outl, in, inl) EVP_CIPHER_CTX *ctx;
unsigned char *out;
int *outl;
unsigned char *in;
int inl;
{
    int bl, i, b;

    bl = ctx->buf_len;
    b = ctx->cipher->block_size;
    *outl = 0;
    if (inl == 0) {
        if (bl != b) {
            return;
        }
    }
    if (bl != 0) {
        if ((bl + inl) < b) {
            memcpy(&(ctx->buf[bl]), in, inl);
            ctx->buf_len += inl;
            return;
        } else {
            i = b - bl;
            if (i != 0) {
                memcpy(&(ctx->buf[bl]), in, i);
            }
            ((void (*)())ctx->cipher->do_cipher)(ctx, out, ctx->buf, b);
            inl -= i;
            in += i;
            out += b;
            *outl += b;
        }
    }
    bl = inl % b;
    inl -= bl;
    if (inl > 0) {
        ((void (*)())ctx->cipher->do_cipher)(ctx, out, in, inl);
        *outl += inl;
    }
    if (bl != 0) {
        memcpy(ctx->buf, &(in[inl]), bl);
    }
    ctx->buf_len = bl;
}
