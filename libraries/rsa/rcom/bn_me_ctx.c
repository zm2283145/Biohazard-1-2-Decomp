// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > bn_me_ctx.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_me_ctx.c).
   BN_ME_CTX_free: destroys a modular exponentiation context through its method. */

#include <stdio.h>
#include "ssl/crypto/bn/bn_2.h"
#include "rcom/bn_me.h"

// src: OPENBN ref/rcom-1.1.0/bn_me_ctx.c BN_ME_CTX_free
void BN_ME_CTX_free(BN_ME_CTX *ctxArg) {
    (*ctxArg->meth->destroyFn)(ctxArg);
}
