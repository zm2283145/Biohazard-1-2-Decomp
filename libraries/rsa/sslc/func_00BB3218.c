// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB3218.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_DecodeFinal: decodes the characters still held.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3218.c. */

#include "http/ssleay_091b_types.h"

extern int EVP_DecodeBlock(unsigned char *t, unsigned char *f, int n);

// src: PES6 src/overlays/https/func_00BB3218.c func_00BB3218
int EVP_DecodeFinal(EVP_ENCODE_CTX *ctx, unsigned char *out, int *outl) {
    int i;
    *outl = 0;
    if (ctx->num != 0) {
        i = EVP_DecodeBlock(out, ctx->enc_data, ctx->num);
        if (i < 0) {
            return -1;
        }
        ctx->num = 0;
        *outl = i;
        return 1;
    } else {
        return 1;
    }
}
