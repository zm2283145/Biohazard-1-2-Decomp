// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BA7608.c */
/* netdnas: computes a1^p1 * a2^p2 mod m with Montgomery multiplication, taking both exponents two bits at a time
   from a table of the powers of both bases. */

/* the shared donor headers' names for what this file uses; a comment gives the likely name */
#define func_00BA5690 func_006D6028 /* BN_MONT_CTX_free */

#include "http/montgomery_state.h"

extern BIGNUM *func_006D4B10(void);                    /* BN_value_one */
extern int func_006D4C00(BIGNUM *a);                   /* BN_num_bits */
extern void func_006D4E18(BIGNUM *a);                  /* BN_init */
extern void func_006D4C48(BIGNUM *a);                  /* BN_clear_free */
extern int func_006D47A0(BIGNUM *rem, BIGNUM *m, BIGNUM *d, BN_CTX *ctx); /* BN_mod */
extern int func_006D51A0(BIGNUM *a, unsigned long w);  /* BN_set_word */
extern int func_006D5658(BIGNUM *a, int n);            /* BN_is_bit_set */
extern int func_006D5408(BIGNUM *a, BIGNUM *b);        /* BN_ucmp */
extern BN_MONT_CTX *func_006D5F98(void);               /* BN_MONT_CTX_new */
extern int func_006D5B60(BIGNUM *r, BIGNUM *a, BIGNUM *b, BN_MONT_CTX *mont, BN_CTX *ctx); /* BN_mod_mul_montgomery */
extern int func_006D5D68(BIGNUM *r, BIGNUM *a, BN_MONT_CTX *mont, BN_CTX *ctx);            /* BN_from_montgomery */
extern int func_006D9600(BN_MONT_CTX *mont, BIGNUM *modulus, BN_CTX *ctx);                 /* BN_MONT_CTX_set_word */

/* likely: BN_mod_exp2_mont (high; same instructions as nethttp's BN_mod_exp2_mont; name held: already a symbol of
   the game) */
// src: PES6 src/overlays/https/func_00BA7608.c func_00BA7608
int func_006D7FA0(BIGNUM *rr, BIGNUM *a1, BIGNUM *p1, BIGNUM *a2, BIGNUM *p2, BIGNUM *m, BN_CTX *ctx,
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
    bits1 = func_006D4C00(p1);
    bits2 = func_006D4C00(p2);
    /* @bug: with both exponents zero the 1 goes into a temporary instead of rr, and the two temporaries are not
       given back to ctx. */
    if ((bits1 == 0) && (bits2 == 0)) {
        func_006D51A0(r, 1);
        return 1;
    }
    bits = (bits1 > bits2) ? (bits1) : (bits2);
    if (in_mont != 0) {
        mont = in_mont;
    } else {
        if ((mont = func_006D5F98()) == 0) {
            goto err;
        }
        if (!func_006D9600(mont, m, ctx)) {
            goto err;
        }
    }
    func_006D4E18(&val[0][0]);
    func_006D4E18(&val[1][1]);
    func_006D4E18(&val[0][1]);
    func_006D4E18(&val[1][0]);
    ts = 1;
    if (func_006D5408(a1, m) >= 0) {
        func_006D47A0(&val[1][0], a1, m, ctx);
        aa1 = &val[1][0];
    } else {
        aa1 = a1;
    }
    if (func_006D5408(a2, m) >= 0) {
        func_006D47A0(&val[0][1], a2, m, ctx);
        aa2 = &val[0][1];
    } else {
        aa2 = a2;
    }
    if (!func_006D5B60(&val[1][0], aa1, &mont->RR, mont, ctx)) {
        goto err;
    }
    if (!func_006D5B60(&val[0][1], aa2, &mont->RR, mont, ctx)) {
        goto err;
    }
    if (!func_006D5B60(&val[1][1], &val[1][0], &val[0][1], mont, ctx)) {
        goto err;
    }
    window = 2;
    k = 1 << window;
    for (x = 0; x < k; x++) {
        if (x >= 2) {
            func_006D4E18(&val[x][0]);
            func_006D4E18(&val[x][1]);
            if (!func_006D5B60(&val[x][0], &val[1][0], &val[x - 1][0], mont, ctx)) {
                goto err;
            }
            if (!func_006D5B60(&val[x][1], &val[1][0], &val[x - 1][1], mont, ctx)) {
                goto err;
            }
        }
        for (y = 2; y < k; y++) {
            func_006D4E18(&val[x][y]);
            if (!func_006D5B60(&val[x][y], &val[x][y - 1], &val[0][1], mont, ctx)) {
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
    if (!func_006D5B60(r, func_006D4B10(), &mont->RR, mont, ctx)) {
        goto err;
    }
    for (;;) {
        xvalue = func_006D5658(p1, wstart);
        yvalue = func_006D5658(p2, wstart);
        if (!(xvalue || yvalue)) {
            if (!start) {
                if (!func_006D5B60(r, r, r, mont, ctx)) {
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
            xvalue |= func_006D5658(p1, wstart - i);
            yvalue += yvalue;
            yvalue |= func_006D5658(p2, wstart - i);
        }

        if (!start) {
            for (j = 0; j < i; j++) {
                if (!func_006D5B60(r, r, r, mont, ctx)) {
                    goto err;
                }
            }
        }

        if (xvalue || yvalue) {
            if (!func_006D5B60(r, r, &val[xvalue][yvalue], mont, ctx)) {
                goto err;
            }
        }
        wstart -= i;
        start = 0;
        if (wstart < 0) {
            break;
        }
    }

    func_006D5D68(rr, r, mont, ctx);
    ret = 1;
err:
    if ((in_mont == 0) && (mont != 0)) {
        func_006D6028(mont);
    }

    ctx->tos -= 2;
    for (i = 0; i < ts; i++) {
        for (j = 0; j < ts; j++) {
            func_006D4C48(&val[i][j]);
        }
    }

    return ret;
}
