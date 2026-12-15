// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA5C50.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   bn_sqr_normal: squares n words: the cross products once, doubled, plus the squares.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA5C50.c. */

extern unsigned long bn_mul_add_words(unsigned long *rp, unsigned long *ap, int num, unsigned long w);

extern unsigned long bn_mul_words(unsigned long *rp, unsigned long *ap, int num, unsigned long w);

extern void bn_sqr_words(unsigned long *rp, unsigned long *ap, int num);

extern unsigned long bn_add_words(unsigned long *rp, unsigned long *ap, unsigned long *bp, int num);

// src: PES6 src/overlays/https/func_00BA5C50.c func_00BA5C50
void bn_sqr_normal(unsigned long *r, unsigned long *a, int n, unsigned long *tmp) {
    int i;
    int j;
    int max;
    unsigned long *ap;
    unsigned long *rp;
    max = n * 2;
    ap = a;
    rp = r;
    rp[0] = (rp[max - 1] = 0);
    rp++;
    j = n;
    if ((--j) > 0) {
        ap++;
        rp[j] = bn_mul_words(rp, ap, j, ap[-1]);
        rp += 2;
    }
    for (i = n - 2; i > 0; i--) {
        unsigned long digit = ap[0];
        j--;
        ap++;
        rp[j] = bn_mul_add_words(rp, ap, j, digit);
        rp += 2;
    }

    bn_add_words(r, r, r, max);
    bn_sqr_words(tmp, a, n);
    bn_add_words(r, r, tmp, max);
}
