// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BB2E68.c */
/* netdnas: feeds base64 text into a streaming decoder, which collects it in lines of up to 64 characters and decodes
   each full line. Returns -1 for bad input, 0 at the end of the data, 1 when more is expected; *outl is the number of
   bytes written. RCOM 1.1.0, the crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2E68.c. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define D_00756058 f2_D_00741E58
#define func_006E3558 func_006D2C90
#endif

#include "ssl/netdnas_sslc.h"

/* class of each 7-bit character: its base64 value, or 0xE0 white space, 0xF0 line feed, 0xF1 carriage return,
   0xF2 end ('-'), 0xFF not allowed; (value | 0x13) == 0xF3 picks out the four that are not data */
extern unsigned char D_00756058[128];

/* likely: EVP_DecodeUpdate (high; SSLeay's encode.c function over EVP_ENCODE_CTX) */
// src: PES6 src/overlays/https/func_00BB2E68.c func_00BB2E68
int func_006E3330(EVP_ENCODE_CTX *ctx, unsigned char *out, int *outl, unsigned char *in, int inl) {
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
    if ((inl == 0) || ((n == 0) && (D_00756058[in[0] & 0x7f] == 0xF2))) {
        rv = 0;
        goto end;
    }
    for (i = 0; i < inl; i++) {
        if (ln >= 80) {
            rv = -1;
            goto end;
        }
        tmp = *(in++);
        v = D_00756058[tmp & 0x7f];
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
                v = func_006E3558(out, d, n);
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
