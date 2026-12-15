// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB8530.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   obj_cmp: orders objects by encoded length, then bytes.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8530.c. */

#include "http/ssleay_091b_types.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
int memcmp_call(const void *, const void *, size_t) __asm__("memcmp");

extern int memcmp_call(const void *, const void *, size_t);

// src: PES6 src/overlays/https/func_00BB8530.c func_00BB8530
int obj_cmp(ASN1_OBJECT **ap, ASN1_OBJECT **bp) {
    int j;
    ASN1_OBJECT *a = *ap;
    ASN1_OBJECT *b = *bp;
    j = a->length - b->length;
    if (j) {
        return j;
    }
    return memcmp_call(a->data, b->data, a->length);
}
