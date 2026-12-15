// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > bn_mod_word.c */
/* NETHTTP.BIN: RCOM's bignum library: the remainder of a bignum by a word, half a word at a time. */

typedef struct bignum_st {
    unsigned long *d;
    int top;
} BIGNUM;

unsigned long BN_mod_word(BIGNUM *a, unsigned long w) {
    unsigned long ret = 0;
    int i;

    for (i = a->top - 1; i >= 0; i--) {
        ret = ((ret << 32) | ((a->d[i] >> 32) & 0xffffffffUL)) % w;
        ret = ((ret << 32) | (a->d[i] & 0xffffffffUL)) % w;
    }
    return ret;
}
