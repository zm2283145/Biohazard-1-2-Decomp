// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BD4F20.c */
/* netdnas: says whether a DES key is one of the sixteen weak or semi-weak keys in the overlay's table. RCOM 1.1.0, the
   crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD4F20.c. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define D_00758990 f2_D_00744790
#endif

#include "http/ssleay_091b_types.h"

extern int memcmp(const void *a, const void *b, size_t length);
extern des_cblock D_00758990[16];                                      /* the weak keys: 0101..01, FEFE..FE, ... */

/* likely: des_is_weak_key (high; SSLeay's set_key.c function over the table of weak DES keys) */
// src: PES6 src/overlays/https/func_00BD4F20.c func_00BD4F20
int func_00704B38(des_cblock *key) {
    int i;
    for (i = 0; i < 16; i++) {
        if (memcmp(D_00758990[i], key, sizeof(des_cblock)) == 0) {
            return 1;
        }
    }

    return 0;
}
