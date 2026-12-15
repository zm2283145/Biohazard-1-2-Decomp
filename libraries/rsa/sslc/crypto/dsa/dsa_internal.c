// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > dsa > dsa_internal.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (dsa_internal.c). DSA_new_internal and DSA_free_internal: the
   default constructor and destructor of the DSA method table. SSL-C adds flags (1 at creation), method_mont_p (a
   Montgomery context, freed with BN_MONT_CTX_free) and moves references after them. */

#include <stdio.h>
#include "rcom/r_com.h"
#include "ssl/crypto/bn/bn_2.h"
#include "ssl/crypto/dsa/dsa_2.h"

// src: OPENBN ref/sslc-2.1.0/crypto/dsa/dsa_internal.c DSA_new_internal
#line 15

/* @bug: the allocation is not checked. */
DSA *DSA_new_internal(void) {
    DSA *ret;

    ret = (DSA *)R_malloc(52);
    ret->pad = 0;
    ret->version = 0;
    ret->write_params = 1;
    ret->p = 0;
    ret->q = 0;
    ret->g = 0;
    ret->pub_key = 0;
    ret->priv_key = 0;
    ret->kinv = 0;
    ret->r = 0;
    ret->method_mont_p = 0;
    ret->flags = 1;
    ret->references = 1;
    return ret;
}
