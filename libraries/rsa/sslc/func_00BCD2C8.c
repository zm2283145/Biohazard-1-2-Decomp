// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCD2C8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_library_cleanup: releases what SSL_library_init and the library's tables hold: ciphers, the random generator,
   object names, extra data and errors.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD2C8.c. */

#include "http/types_5.h"

extern void *R_rand_get_default(void);

extern void EVP_OBJ_cleanup(void), R_rand_free(void *), OBJ_NAME_cleanup(s32), OBJ_cleanup(void),
    SSLCERT_STORE_CTX_cleanup_ex_data(void), SSL_feature_reset(void), ERR_remove_state(s32), ERR_free_strings(void);

// src: PES6 src/overlays/https/func_00BCD2C8.c func_00BCD2C8
s32 SSL_library_cleanup(void) {
    EVP_OBJ_cleanup();
    R_rand_free(R_rand_get_default());
    OBJ_NAME_cleanup(-1);
    OBJ_cleanup();
    SSLCERT_STORE_CTX_cleanup_ex_data();
    SSL_feature_reset();
    ERR_remove_state(0);
    ERR_free_strings();
    return 1;
}
