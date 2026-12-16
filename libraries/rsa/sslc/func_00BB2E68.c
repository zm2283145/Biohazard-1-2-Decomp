// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB2E68.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_DecodeUpdate: base64 decoding by lines; returns 1 to continue, 0 at the end of the data and -1 on bad input or
   a line of 80 characters or more.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2E68.c. */

#include "http/ssleay_091b_types.h"

unsigned char D_00716980[128] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xE0, 0xF0, 0xFF, 0xFF, 0xF1, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xE0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x3E, 0xFF, 0xF2, 0xFF, 0x3F,
    0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF,
    0xFF, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E,
    0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28,
    0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};

extern int EVP_DecodeBlock(unsigned char *t, unsigned char *f, int n);

// src: PES6 src/overlays/https/func_00BB2E68.c func_00BB2E68
int EVP_DecodeUpdate(EVP_ENCODE_CTX *ctx, unsigned char *out, int *outl, unsigned char *in, int inl) {
    int seof = -1;
    int eof = 0;
    int rv = -1;
    int ret = 0;
    int i;
    int v;
    int tmp;
    int n;
    int ln;
    int tmp2;
    int exp_nl;
    unsigned char *d;
    n = ctx->num;
    d = ctx->enc_data;
    ln = ctx->line_num;
    exp_nl = ctx->expect_nl;
    if ((inl == 0) || ((n == 0) && (D_00716980[in[0] & 0x7f] == 0xF2))) {
        rv = 0;
        goto end;
    }
    for (i = 0; i < inl; i++) {
        if (ln >= 80) {
            rv = -1;
            goto end;
        }
        tmp = *(in++);
        v = D_00716980[tmp & 0x7f];
        if (!((v | 0x13) == 0xF3)) {
            d[n++] = tmp;
            ln++;
        } else if (v == 0xFF) {
            rv = -1;
            goto end;
        }
        if (tmp == '=') {
            if (seof == (-1)) {
                seof = n;
            }
            eof++;
        }
        if (v == 0xF0) {
            ln = 0;
            if (exp_nl) {
                exp_nl = 0;
                continue;
            }
        }
        exp_nl = 0;
        if (((i + 1) == inl) && (((n & 3) == 0) || eof)) {
            v = 0xF2;
        }
        if ((v == 0xF2) || (n >= 64)) {
            if ((v != 0xF2) && (n >= 64)) {
                exp_nl = 1;
            }
            tmp2 = v;
            if (n > 0) {
                v = EVP_DecodeBlock(out, d, n);
                if (v < 0) {
                    rv = 0;
                    goto end;
                }
                n = 0;
                ret += v - eof;
            } else {
                eof = 1;
                v = 0;
            }
            if ((v < ctx->length) && eof) {
                rv = 0;
                goto end;
            } else {
                ctx->length = v;
            }
            if (seof >= 0) {
                rv = 0;
                goto end;
            }
            out += v;
        }
    }

    rv = 1;
end:
    *outl = ret;

    ctx->num = n;
    ctx->line_num = ln;
    ctx->expect_nl = exp_nl;
    return rv;
}
