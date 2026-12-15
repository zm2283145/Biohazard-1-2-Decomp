// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB2C70.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_EncodeFinal: encodes the bytes still held, with a newline, and ends the string.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2C70.c. */

#include "http/ssleay_091b_types.h"

extern int EVP_EncodeBlock(unsigned char *t, unsigned char *f, int dlen);

// src: PES6 src/overlays/https/func_00BB2C70.c func_00BB2C70
void EVP_EncodeFinal(EVP_ENCODE_CTX *ctx, unsigned char *out, int *outl) {
    unsigned int ret = 0;
    if (ctx->num != 0) {
        ret = EVP_EncodeBlock(out, ctx->enc_data, ctx->num);
        out[ret++] = '\n';
        out[ret] = '\0';
        ctx->num = 0;
    }
    *outl = ret;
}
