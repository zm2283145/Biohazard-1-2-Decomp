// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > r_rand.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_rand.c). The random generator objects of RCOM
   (R_rand_*): a 20-byte object of three methods (bytes, seed, ctrl), a state and flags. ctrl commands: 1 init, 2
   cleanup, 3 entropy count, 16 add entropy. */

#include "rcom/r_rand.h"
#include "rcom/r_com.h"
#include <string.h>

// src: OPENBN ref/rcom-1.1.0/r_rand.c R_rand_set_default
int R_rand_set_default(RRandMeth *meth) {
    RRandMeth *old = R_rand_get_default();
    R_rand_free(old);
    memcpy(old, meth, 20);
    return 0;
}

// src: OPENBN ref/rcom-1.1.0/r_rand.c R_rand_seed
int R_rand_seed(RRandMeth *rand, void *data, unsigned int len) {
    if (rand == 0 || rand->seedFn == 0) {
        return -1;
    } else {
        return rand->seedFn(rand, data, len);
    }
}

// src: OPENBN ref/rcom-1.1.0/r_rand.c R_rand_bytes
int R_rand_bytes(RRandMeth *rand, void *buf, unsigned int len) {
    if (rand == 0 || rand->bytesFn == 0) {
        return -1;
    } else {
        return rand->bytesFn(rand, buf, len);
    }
}

// src: OPENBN ref/rcom-1.1.0/r_rand.c R_rand_free
#line 72

void R_rand_free(RRandMeth *rand) {
    if (rand == 0) {
        return;
    }
    if (rand->ctrlFn != 0) {
        rand->ctrlFn(rand, 2, rand);
    }
    if (rand->flags & 1) {
        R_free(rand);
    }
}

// src: OPENBN ref/rcom-1.1.0/r_rand.c R_rand_add_entropy
int R_rand_add_entropy(RRandMeth *rand, int source) {
    if (rand == 0 || rand->ctrlFn == 0) {
        return 0;
    }
    return rand->ctrlFn(rand, 16, &source);
}
