// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > bn_me_modexp.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_me_modexp.c).
   BN_ME_CTX_mod_exp: r = a^p on the context's modulus, with the trivial cases handled first. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "nethttp/sslc-2.1.0/crypto/bn/bn_lcl.h"
#include "rcom/bn_me.h"

void bn_zexpand(BIGNUM *a, int words);

// src: OPENBN ref/rcom-1.1.0/bn_me_modexp.c BN_ME_CTX_mod_exp
int BN_ME_CTX_mod_exp(mectx, r, a, p, unused5, ctx)
BN_ME_CTX *mectx;
BIGNUM *r;
BIGNUM *a;
BIGNUM *p;
void *unused5;
BN_CTX *ctx;
{
    if (a->top == 0 || (a->top == 1 && a->d[0] == 0)) {
        BN_set_word(r, 0);
        return (0);
    }
    if (p != 0) {
        if (p->top == 0 || (p->top == 1 && p->d[0] == 0)) {
            BN_set_word(r, 1);
            return (0);
        } else if (p->top == 1 && p->d[0] == 1) {
            BN_copy(r, a);
            return (0);
        }
    }
    /* match: Outbreak calls bn_zexpand */
    bn_zexpand(a, mectx->meth->nwords);

    return ((*mectx->meth->opFn)(mectx, r, a, p, ctx));
}
