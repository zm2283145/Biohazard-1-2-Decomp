// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD4F20.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   des_is_weak_key: true for one of the 16 known weak and semi-weak keys.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD4F20.c. */

#include "http/ssleay_091b_types.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
int memcmp_call(const void *, const void *, size_t) __asm__("memcmp");

extern int memcmp_call(const void *, const void *, size_t);

extern des_cblock D_00719280[16];

// src: PES6 src/overlays/https/func_00BD4F20.c func_00BD4F20
int des_is_weak_key(des_cblock *key) {
    int i;
    for (i = 0; i < 16; i++) {
        if (memcmp_call(D_00719280[i], key, sizeof(des_cblock)) == 0) {
            return 1;
        }
    }

    return 0;
}
