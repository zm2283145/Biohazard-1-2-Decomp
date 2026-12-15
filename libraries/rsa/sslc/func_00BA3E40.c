// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA3E40.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_mod_inverse: the inverse of a modulo n by the extended Euclidean algorithm, using six of the context's scratch
   numbers; returns 0 when a and n are not coprime.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA3E40.c. */

typedef struct bignum_st {
    unsigned long *d;
    int top;
    int max;
    int neg;
    int flags;
} BIGNUM;

typedef struct bignum_ctx {
    int tos;
    BIGNUM bn[12 + 1];
    unsigned char reserved_108[4];
} BN_CTX;

extern BIGNUM *BN_new(void);

extern BIGNUM *BN_copy(BIGNUM *a, BIGNUM *b);

extern int BN_sub(BIGNUM *r, BIGNUM *a, BIGNUM *b);

extern int BN_add(BIGNUM *r, BIGNUM *a, BIGNUM *b);

extern int BN_mod(BIGNUM *rem, BIGNUM *m, BIGNUM *d, BN_CTX *ctx);

extern int BN_div(BIGNUM *dv, BIGNUM *rem, BIGNUM *m, BIGNUM *d, BN_CTX *ctx);

extern int BN_mul(BIGNUM *r, BIGNUM *a, BIGNUM *b, BN_CTX *ctx);

extern int BN_set_word(BIGNUM *a, unsigned long w);

extern void BN_free(BIGNUM *a);

// src: PES6 src/overlays/https/func_00BA3E40.c func_00BA3E40
BIGNUM *BN_mod_inverse(BIGNUM *in, BIGNUM *a, BIGNUM *n, BN_CTX *ctx) {
    BIGNUM *A;
    BIGNUM *B;
    BIGNUM *X;
    BIGNUM *Y;
    BIGNUM *M;
    BIGNUM *D;
    BIGNUM *R;
    BIGNUM *T;
    BIGNUM *ret = 0;
    int sign;

    A = &ctx->bn[ctx->tos];
    B = &ctx->bn[ctx->tos + 1];
    X = &ctx->bn[ctx->tos + 2];
    D = &ctx->bn[ctx->tos + 3];
    M = &ctx->bn[ctx->tos + 4];
    Y = &ctx->bn[ctx->tos + 5];
    ctx->tos += 6;
    if (in == 0) {
        R = BN_new();
    } else {
        R = in;
    }
    if (R == 0) {
        goto err;
    }
    BN_set_word(X, 0);
    BN_set_word(Y, 1);
    if (BN_copy(A, a) == 0) {
        goto err;
    }
    if (BN_copy(B, n) == 0) {
        goto err;
    }
    sign = 1;
    while (!((B->top == 0) || ((B->top == 1) && (B->d[0] == ((unsigned long)0))))) {
        if (!BN_div(D, M, A, B, ctx)) {
            goto err;
        }
        T = A;
        A = B;
        B = M;
        if (!BN_mul(T, D, X, ctx)) {
            goto err;
        }
        if (!BN_add(T, T, Y)) {
            goto err;
        }
        M = Y;
        Y = X;
        X = T;
        sign = -sign;
    }

    if (sign < 0) {
        if (!BN_sub(Y, n, Y)) {
            goto err;
        }
    }
    if ((A->top == 1) && (A->d[0] == ((unsigned long)1))) {
        if (!BN_mod(R, Y, n, ctx)) {
            goto err;
        }
    } else {
        goto err;
    }
    ret = R;
err:
    if ((ret == 0) && (in == 0)) {
        BN_free(R);
    }

    ctx->tos -= 6;
    return ret;
}
