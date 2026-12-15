// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA5810.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   bn_mul_normal: schoolbook product of two word arrays, longer one first, four rows per pass.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA5810.c. */

extern unsigned long bn_mul_add_words(unsigned long *rp, unsigned long *ap, int num, unsigned long w);

extern unsigned long bn_mul_words(unsigned long *rp, unsigned long *ap, int num, unsigned long w);

// src: PES6 src/overlays/https/func_00BA5810.c func_00BA5810
void bn_mul_normal(unsigned long *r, unsigned long *a, int na, unsigned long *b, int nb) {
    unsigned long *rr;
    if (na < nb) {
        int itmp;
        unsigned long *ltmp;
        itmp = na;
        na = nb;
        nb = itmp;
        ltmp = a;
        a = b;
        b = ltmp;
    }
    rr = &r[na];
    rr[0] = bn_mul_words(r, a, na, b[0]);
    for (;;) {
        if ((--nb) <= 0) {
            return;
        }
        rr[1] = bn_mul_add_words(&r[1], a, na, b[1]);
        if ((--nb) <= 0) {
            return;
        }
        rr[2] = bn_mul_add_words(&r[2], a, na, b[2]);
        if ((--nb) <= 0) {
            return;
        }
        rr[3] = bn_mul_add_words(&r[3], a, na, b[3]);
        if ((--nb) <= 0) {
            return;
        }
        rr[4] = bn_mul_add_words(&r[4], a, na, b[4]);
        rr += 4;
        r += 4;
        b += 4;
    }
}
