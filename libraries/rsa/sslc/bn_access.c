// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > bn_access.c */
/* RSA's SSL-C as linked into NETHTTP.BIN: small big-number functions. Names from the game's symbol lists (MH1's
   symbols). */

typedef struct {
    unsigned int *d;
    int top;
    int max;
    int neg;
    int flags;
} BIGNUM;

/* 0x14 */

extern unsigned char D_0071B418[];

BIGNUM D_0071B420 = {
    (unsigned int *)D_0071B418, 1, 1, 0, 0,
};

/* one */
BIGNUM *BN_value_one(void) {
    return &D_0071B420;
}
