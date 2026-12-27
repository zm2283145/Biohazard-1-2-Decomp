// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > rcom > bn_genexp.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_genexp.c). The exponent programs of the word
   method: BN_gen_exp_bits serializes an exponent into a header [lenHi, lenLo, windowBits, tableSize] and the windows of
   BN_gen_exp_string. The public exponents 3, 17 and 65537 use precomputed tables. */

/* the donor headers' and sources' names for these */
#define g_exp_tab_e17 D_0071B470
#define g_exp_tab_e3 D_0071B460
#define g_exp_tab_e65537 D_0071B480
#define g_gen_exp_mode_tab D_007153B0
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "nethttp/sslc-2.1.0/crypto/bn/bn_lcl.h"
#include "rcom/bn_me.h"

extern const unsigned char g_exp_tab_e3[12];

extern const unsigned char g_exp_tab_e17[12];

extern const unsigned char g_exp_tab_e65537[12];

extern unsigned char D_0071B4C8[];
extern unsigned char D_0071B4CC[];

unsigned int D_0071B490[8] = {
    0x00010006U, 0x00010002U, 0x00010003U, 0x00010002U, 0x00010004U, 0x00010002U, 0x00010003U, 0x00010002U,
};

unsigned int D_0071B4B0[4] = {
    0x00010005U, 0x00010002U, 0x00010003U, 0x00010002U,
};

unsigned int D_0071B4C0[4] = {
    0x00010004U, 0x00010002U, 0x00010003U, 0x00010002U,
};

const unsigned char *D_007153B0[7] = {
    (const unsigned char *)(D_0071B4CC + 0x3),
    (const unsigned char *)(D_0071B4CC + 0x2), (const unsigned char *)D_0071B4CC,
    (const unsigned char *)D_0071B4C8, (const unsigned char *)D_0071B4C0, (const unsigned char *)D_0071B4B0,
    (const unsigned char *)D_0071B490,
};

const unsigned char D_0071B460[12] = {
    0, 8, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0,
};

const unsigned char D_0071B470[12] = {
    0, 8, 1, 1, 1, 4, 1, 0, 0, 0, 0, 0,
};

const unsigned char D_0071B480[12] = {
    0, 8, 1, 1, 1, 0x10, 1, 0, 0, 0, 0, 0,
};

/* match: 64-bit words */
// src: OPENBN ref/rcom-1.1.0/bn_genexp.c BN_gen_exp_bits
int BN_gen_exp_bits(e, out, flags, ctx)
BIGNUM *e;
unsigned char **out;
int flags;
BN_CTX *ctx;
{
    int nbits;
    int n;
    int nbytes;
    int windowBits, tableSize;
    unsigned char *buf;
    BIGNUM *tmp;

    buf = 0;

    nbits = e->top * BN_BITS2;

    tmp = &(ctx->bn[ctx->tos]);

    if (e->top == 0) {
        return (0);
    }

    if (e->top == 1) {
        if (e->top == 1 && e->d[0] == 0x10001) {
            buf = (unsigned char *)g_exp_tab_e65537;
        } else if (e->d[0] == 17 && e->top == 1) {
            buf = (unsigned char *)g_exp_tab_e17;
        } else if (e->d[0] == 3 && e->top == 1) {
            buf = (unsigned char *)g_exp_tab_e3;
        }
        windowBits = 1;
        tableSize = 1;
        n = 64;
    } else {
        if (nbits >= 256) {
            windowBits = 5;
            tableSize = 16;
            n = 13;
        } else {
            if (nbits >= 128) {
                windowBits = 4;
                tableSize = 8;
                n = 16;
            } else {
                windowBits = 3;
                tableSize = 4;
                n = 22;
            }
        }
    }

    nbytes = (e->top * n + 5) / 4;

    if (buf == 0) {
        bn_wexpand(tmp, nbytes);
        buf = (unsigned char *)tmp->d;
        n = BN_gen_exp_string(buf + 4, e, windowBits);
        n = n + 2;
        buf[0] = (n >> 8) & 0xff;
        buf[1] = n & 0xff;
        buf[2] = windowBits;
        buf[3] = tableSize;
    } else {
        n = 8;
    }

    *out = buf;
    return (n + 2);
}

extern const unsigned char *g_gen_exp_mode_tab[7];

// src: OPENBN ref/rcom-1.1.0/bn_genexp.c BN_gen_exp_string
int BN_gen_exp_string(buf, e, mode)
unsigned char *buf;
BIGNUM *e;
int mode;
{
    unsigned char *p;
    unsigned int mask;
    const unsigned char *tbl;
    BN_ULONG cur, next, w;
    BN_ULONG *dp;
    int retlen;
    unsigned int k;
    unsigned int acc;
    unsigned int idx;
    int nbits;
    unsigned int c;
    unsigned int bits;
    int n;

    if (mode > 6) {
        mode = 6;
    }
    tbl = g_gen_exp_mode_tab[mode];
    mask = (1 << mode) - 1;
    bits = 0;
    nbits = e->top * BN_BITS2;
    p = buf + (((e->top * BN_BITS2 + mode - 1) / mode) * 2 + 2);
    *p-- = 0;
    *p-- = 0;
    n = e->top;
    dp = e->d;
    cur = w = *dp++;
    if (n < 2) {
        next = 0;
    } else {
        next = *dp++;
    }
    acc = 0;
    retlen = 0;

    for (;;) {
        for (;;) {
            idx = (int)cur & mask;
            c = tbl[idx];
            if (c == 0) {
                break;
            }
            acc += c;
            if (acc >= 256) {
                *p-- = acc;
                acc -= 256;
                *p-- = 0;
            }
            bits += c;
            if (bits >= BN_BITS2) {
                if (n < 2) {
                    break;
                }
                n--;
                w = next;
                next = (n >= 2) ? *dp++ : 0;
                bits -= BN_BITS2;
            }
            if (bits == 0) {
                cur = w;
            } else {
                cur = (w >> bits) | (next << (BN_BITS2 - bits));
            }
        }
        k = idx;
        if (idx == 0) {
            break;
        }
        *p-- = acc;
        acc = mode;
        *p-- = k;
        bits += mode;
        if (bits >= BN_BITS2) {
            if (n < 2) {
                break;
            }
            n--;
            w = next;
            next = (n >= 2) ? *dp++ : 0;
            bits -= BN_BITS2;
        }
        if (bits == 0) {
            cur = w;
        } else {
            cur = (w >> bits) | (next << (BN_BITS2 - bits));
        }
    }
    p++;
    retlen = 2;
    while (*p != 0) {
        buf[0] = p[0];
        buf[1] = p[1];
        buf += 2;
        p += 2;
        retlen += 2;
    }
    buf[0] = 0;
    buf[1] = 0;
    return (retlen);
}
