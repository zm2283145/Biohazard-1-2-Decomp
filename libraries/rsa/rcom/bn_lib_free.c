// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > bn_lib_free.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_lib_free.c).
   BN_init: clears a number that lives on the stack or inside another structure. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/bn/bn_lcl_2.h"

/* BN_init, an RCOM addition: clears a BIGNUM that lives on the stack or inside another structure. */
// src: OPENBN ref/rcom-1.1.0/bn_lib_free.c BN_init
void BN_init(a) BIGNUM *a;
{
    memset(a, 0, sizeof(BIGNUM));
}
