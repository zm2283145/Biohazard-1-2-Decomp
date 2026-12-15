// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCD178.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_library_init: resets the feature flags, registers the algorithms and certificate provider, starts the big
   number library, makes the SHA-1 generator the default and enables time.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD178.c. */

#include "http/m2c.h"

extern s32 BN_default_init(void);

extern s32 SSLCERT_normal_setup(void);

M2C_UNK R_rand_set_default(s32);

s32 R_rand_meth_sha1(M2C_UNK);

extern void SSL_library_evp_setup(void);

extern s32 SSL_feature_reset(void);

extern void SSL_enable_time(void);

// src: PES6 src/overlays/https/func_00BCD178.c func_00BCD178
s32 SSL_library_init(void) {
    SSL_feature_reset();
    SSL_library_evp_setup();
    SSLCERT_normal_setup();
    BN_default_init();
    R_rand_set_default(R_rand_meth_sha1(0));
    SSL_enable_time();
    return 1;
}
