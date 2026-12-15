// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD4F90.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: des_set_key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD4F90.c. */

#include "nethttp/sslc/common_global.h"

typedef unsigned char des_cblock[8];

typedef struct des_ks_struct {
    union {
        des_cblock _;
        unsigned long pad[2];
    } ks;
} des_key_schedule[16];

extern const unsigned long D_0071E1A0[8][64];

extern int des_check_parity(des_cblock *key);

extern int des_is_weak_key(des_cblock *key);

// src: PES6 src/overlays/https/func_00BD4F90.c func_00BD4F90
int des_set_key(des_cblock *key, des_key_schedule schedule) {
    extern int D_00719300[16];
    register unsigned long c;
    register unsigned long d;
    register unsigned long t;
    register unsigned long s;
    register unsigned long t2;
    register unsigned char *in;
    register unsigned long *k;
    register int i;
    if (get_common_global()->des_check_key) {
        if (!des_check_parity(key)) {
            return -1;
        }
        if (des_is_weak_key(key)) {
            return -2;
        }
    }
    k = (unsigned long *)schedule;
    in = (unsigned char *)key;
    c = (unsigned long)(*(in++)), c |= ((unsigned long)(*(in++))) << 8L, c |= ((unsigned long)(*(in++))) << 16L,
    c |= ((unsigned long)(*(in++))) << 24L;
    d = (unsigned long)(*(in++)), d |= ((unsigned long)(*(in++))) << 8L, d |= ((unsigned long)(*(in++))) << 16L,
    d |= ((unsigned long)(*(in++))) << 24L;
    t = ((d >> 4) ^ c) & 0x0f0f0f0fL, c ^= t, d ^= t << 4;
    t = ((c << (16 - (-2))) ^ c) & 0xcccc0000L, c = (c ^ t) ^ (t >> (16 - (-2)));
    t = ((d << (16 - (-2))) ^ d) & 0xcccc0000L, d = (d ^ t) ^ (t >> (16 - (-2)));
    t = ((d >> 1) ^ c) & 0x55555555L, c ^= t, d ^= t << 1;
    t = ((c >> 8) ^ d) & 0x00ff00ffL, d ^= t, c ^= t << 8;
    t = ((d >> 1) ^ c) & 0x55555555L, c ^= t, d ^= t << 1;
    d = ((((d & 0x000000ffL) << 16L) | (d & 0x0000ff00L)) | ((d & 0x00ff0000L) >> 16L)) | ((c & 0xf0000000L) >> 4L);
    c &= 0x0fffffffL;
    for (i = 0; i < 16; i++) {
        if (D_00719300[i]) {
            c = (c >> 2L) | (c << 26L);
            d = (d >> 2L) | (d << 26L);
        } else {
            c = (c >> 1L) | (c << 27L);
            d = (d >> 1L) | (d << 27L);
        }
        c &= 0x0fffffffL;
        d &= 0x0fffffffL;
        s = ((D_0071E1A0[0][c & 0x3f] | D_0071E1A0[1][((c >> 6) & 0x03) | ((c >> 7L) & 0x3c)]) |
             D_0071E1A0[2][((c >> 13) & 0x0f) | ((c >> 14L) & 0x30)]) |
            D_0071E1A0[3][(((c >> 20) & 0x01) | ((c >> 21L) & 0x06)) | ((c >> 22L) & 0x38)];
        t = ((D_0071E1A0[4][d & 0x3f] | D_0071E1A0[5][((d >> 7L) & 0x03) | ((d >> 8L) & 0x3c)]) |
             D_0071E1A0[6][(d >> 15L) & 0x3f]) |
            D_0071E1A0[7][((d >> 21L) & 0x0f) | ((d >> 22L) & 0x30)];
        t2 = ((t << 16L) | (s & 0x0000ffffL)) & 0xffffffffL;
        *(k++) = ((t2 >> 30) + (t2 << (32 - 30))) & 0xffffffffL;
        t2 = (s >> 16L) | (t & 0xffff0000L);
        *(k++) = ((t2 >> 26) + (t2 << (32 - 26))) & 0xffffffffL;
    }

    return 0;
}
