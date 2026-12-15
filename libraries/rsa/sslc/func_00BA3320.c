// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BA3320.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BN_uadd.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA3320.c. */

#include "http/ssleay_091b_types.h"

extern unsigned long bn_add_words(unsigned long *rp, unsigned long *ap, unsigned long *bp, int num);

extern BIGNUM *bn_expand2(BIGNUM *b, int bits);

// src: PES6 src/overlays/https/func_00BA3320.c func_00BA3320
int BN_uadd(BIGNUM *r, BIGNUM *a, BIGNUM *b) {
    register int i;
    int max;
    int min;
    unsigned long *ap;
    unsigned long *bp;
    unsigned long *rp;
    unsigned long carry;
    unsigned long t1;
    BIGNUM *tmp;

    if (a->top < b->top) {
        tmp = a;
        a = b;
        b = tmp;
    }
    max = a->top;
    min = b->top;
    if ((((max + 1) <= r->max) ? (r) : (bn_expand2(r, max + 1))) == ((void *)0)) {
        return 0;
    }
    r->top = max;
    ap = a->d;
    bp = b->d;
    rp = r->d;
    carry = 0;
    carry = bn_add_words(rp, ap, bp, min);
    rp += min;
    ap += min;
    bp += min;
    i = min;
    if (carry) {
        while (i < max) {
            i++;
            t1 = *(ap++);
            if ((*(rp++) = t1 + 1) >= t1) {
                carry = 0;
                break;
            }
        }

        if ((i >= max) && carry) {
            *(rp++) = 1;
            r->top++;
        }
    }
    if (rp != ap) {
        for (; i < max; i++) {
            *(rp++) = *(ap++);
        }
    }
    return 1;
}
