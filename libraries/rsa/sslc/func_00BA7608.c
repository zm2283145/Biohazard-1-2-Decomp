// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA7608.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BN_mod_exp2_mont.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA7608.c. */

#include "http/ssleay_091b_types.h"

typedef struct bn_mont_ctx_st {
    unsigned char reserved_00[12];
    BIGNUM RR;
    unsigned char reserved_20[56];
} BN_MONT_CTX;

extern BIGNUM *BN_value_one(void);

extern int BN_num_bits(BIGNUM *a);

extern void BN_init(BIGNUM *);

extern void BN_clear_free(BIGNUM *a);

extern int BN_mod(BIGNUM *rem, BIGNUM *m, BIGNUM *d, BN_CTX *ctx);

extern int BN_set_word(BIGNUM *a, unsigned long w);

extern int BN_is_bit_set(BIGNUM *a, int n);

extern int BN_ucmp(BIGNUM *a, BIGNUM *b);

extern BN_MONT_CTX *BN_MONT_CTX_new(void);

extern int BN_mod_mul_montgomery(BIGNUM *r, BIGNUM *a, BIGNUM *b, BN_MONT_CTX *mont, BN_CTX *ctx);

extern int BN_from_montgomery(BIGNUM *r, BIGNUM *a, BN_MONT_CTX *mont, BN_CTX *ctx);

extern void BN_MONT_CTX_free(BN_MONT_CTX *mont);

extern int BN_MONT_CTX_set_word(BN_MONT_CTX *mont, BIGNUM *modulus, BN_CTX *ctx);

/* @bug: with both exponents zero the 1 is put in a temporary, rr is never written and the two BN_CTX temporaries are
   not given back. */
// src: PES6 src/overlays/https/func_00BA7608.c func_00BA7608
int BN_mod_exp2_mont(BIGNUM *rr, BIGNUM *a1, BIGNUM *p1, BIGNUM *a2, BIGNUM *p2, BIGNUM *m, BN_CTX *ctx,
                     BN_MONT_CTX *in_mont) {
    int i;
    int j;
    int k;
    int bits;
    int bits1;
    int bits2;
    int ret = 0;
    int wstart;
    int wend;
    int window;
    int xvalue;
    int yvalue;
    int start = 1;
    int ts = 0;
    int x;
    int y;
    BIGNUM *d;
    BIGNUM *aa1;
    BIGNUM *aa2;
    BIGNUM *r;
    BIGNUM val[4][4];
    BN_MONT_CTX *mont = 0;
    if (!(m->d[0] & 1)) {
        return 0;
    }
    d = &ctx->bn[ctx->tos++];
    r = &ctx->bn[ctx->tos++];
    bits1 = BN_num_bits(p1);
    bits2 = BN_num_bits(p2);
    if ((bits1 == 0) && (bits2 == 0)) {
        BN_set_word(r, 1);
        return 1;
    }
    bits = (bits1 > bits2) ? (bits1) : (bits2);
    if (in_mont != 0) {
        mont = in_mont;
    } else {
        if ((mont = BN_MONT_CTX_new()) == 0) {
            goto err;
        }
        if (!BN_MONT_CTX_set_word(mont, m, ctx)) {
            goto err;
        }
    }
    BN_init(&val[0][0]);
    BN_init(&val[1][1]);
    BN_init(&val[0][1]);
    BN_init(&val[1][0]);
    ts = 1;
    if (BN_ucmp(a1, m) >= 0) {
        BN_mod(&val[1][0], a1, m, ctx);
        aa1 = &val[1][0];
    } else {
        aa1 = a1;
    }
    if (BN_ucmp(a2, m) >= 0) {
        BN_mod(&val[0][1], a2, m, ctx);
        aa2 = &val[0][1];
    } else {
        aa2 = a2;
    }
    if (!BN_mod_mul_montgomery(&val[1][0], aa1, &mont->RR, mont, ctx)) {
        goto err;
    }
    if (!BN_mod_mul_montgomery(&val[0][1], aa2, &mont->RR, mont, ctx)) {
        goto err;
    }
    if (!BN_mod_mul_montgomery(&val[1][1], &val[1][0], &val[0][1], mont, ctx)) {
        goto err;
    }
    window = 2;
    k = 1 << window;
    for (x = 0; x < k; x++) {
        if (x >= 2) {
            BN_init(&val[x][0]);
            BN_init(&val[x][1]);
            if (!BN_mod_mul_montgomery(&val[x][0], &val[1][0], &val[x - 1][0], mont, ctx)) {
                goto err;
            }
            if (!BN_mod_mul_montgomery(&val[x][1], &val[1][0], &val[x - 1][1], mont, ctx)) {
                goto err;
            }
        }
        for (y = 2; y < k; y++) {
            BN_init(&val[x][y]);
            if (!BN_mod_mul_montgomery(&val[x][y], &val[x][y - 1], &val[0][1], mont, ctx)) {
                goto err;
            }
        }
    }

    ts = k;
    start = 1;
    xvalue = 0;
    yvalue = 0;
    wstart = bits - 1;
    wend = 0;
    if (!BN_mod_mul_montgomery(r, BN_value_one(), &mont->RR, mont, ctx)) {
        goto err;
    }
    for (;;) {
        xvalue = BN_is_bit_set(p1, wstart);
        yvalue = BN_is_bit_set(p2, wstart);
        if (!(xvalue || yvalue)) {
            if (!start) {
                if (!BN_mod_mul_montgomery(r, r, r, mont, ctx)) {
                    goto err;
                }
            }
            wstart--;
            if (wstart < 0) {
                break;
            }
            continue;
        }
        j = wstart;
        wend = 0;
        for (i = 1; i < window; i++) {
            if ((wstart - i) < 0) {
                break;
            }
            xvalue += xvalue;
            xvalue |= BN_is_bit_set(p1, wstart - i);
            yvalue += yvalue;
            yvalue |= BN_is_bit_set(p2, wstart - i);
        }

        if (!start) {
            for (j = 0; j < i; j++) {
                if (!BN_mod_mul_montgomery(r, r, r, mont, ctx)) {
                    goto err;
                }
            }
        }

        if (xvalue || yvalue) {
            if (!BN_mod_mul_montgomery(r, r, &val[xvalue][yvalue], mont, ctx)) {
                goto err;
            }
        }
        wstart -= i;
        start = 0;
        if (wstart < 0) {
            break;
        }
    }

    BN_from_montgomery(rr, r, mont, ctx);
    ret = 1;
err:
    if ((in_mont == 0) && (mont != 0)) {
        BN_MONT_CTX_free(mont);
    }

    ctx->tos -= 2;
    for (i = 0; i < ts; i++) {
        for (j = 0; j < ts; j++) {
            BN_clear_free(&val[i][j]);
        }
    }

    return ret;
}
