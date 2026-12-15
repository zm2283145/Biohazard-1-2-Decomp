// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAD930.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   crypto_sslc_random_gen_rand: draws bytes from RCOM's default random generator.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAD930.c. */

#include "http/types_5.h"

extern void *R_rand_get_default(void);

extern u32 R_rand_bytes(void *, u32, u32);

// src: PES6 src/overlays/https/func_00BAD930.c func_00BAD930
s32 crypto_sslc_random_gen_rand(void *context, u32 first, u32 second, u32 *out) {
    *out = R_rand_bytes(R_rand_get_default(), second, first);
    return 0;
}
