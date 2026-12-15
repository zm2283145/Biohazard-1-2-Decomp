// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > dsa > dsa_sign_cb.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (dsa_sign_cb.c). dsa_sign_cb and dsa_sign_setup_cb: DSA_sign and
   DSA_sign_setup of SSLeay (crypto/dsa/dsa_sign.c) with BIGNUMs on the stack, the Montgomery context cached and BN_rand
   with a random object. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "nethttp/sslc-2.1.0/crypto/asn1/asn1.h"
#include "nethttp/sslc-2.1.0/crypto/dsa/dsa.h"
#include "rcom/r_rand.h"
#line 30  /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/crypto/dsa/dsa_sign_cb.c dsa_sign_setup_cb
#line 109

/* @bug: when BN_CTX_new fails, the cleanup wipes k before BN_init has set it up. */
int dsa_sign_setup_cb(dsa, ctx_in, kinvp, rp)
DSA *dsa;
BN_CTX *ctx_in;
BIGNUM **kinvp;
BIGNUM **rp;
{
    int ret = 0;
    BN_CTX *ctx;
    BIGNUM k;
    BIGNUM *kinv = NULL;
    BIGNUM *r = NULL;

    if (ctx_in == NULL) {
        if ((ctx = BN_CTX_new()) == NULL) {
            goto err;
        }
    } else {
        ctx = ctx_in;
    }

    if ((dsa->method_mont_p == NULL) && (dsa->flags & 1)) {
        if ((dsa->method_mont_p = (char *)BN_MONT_CTX_new()) != NULL) {
            if (!BN_MONT_CTX_set_word((BN_MONT_CTX *)dsa->method_mont_p, dsa->p, ctx)) {
                goto err;
            }
        }
    }

    BN_init(&k);
    kinv = NULL;
    r = BN_new();
    if (r == NULL) {
        goto err;
    }

    for (;;) {
        if (!BN_rand(&k, R_rand_get_default(), BN_num_bits(dsa->q), 1, 0)) {
            goto err;
        }
        if (BN_cmp(&k, dsa->q) >= 0) {
            BN_sub(&k, &k, dsa->q);
        }
        if (!BN_is_zero(&k)) {
            break;
        }
    }

    if (!BN_mod_exp_mont(r, dsa->g, &k, dsa->p, ctx, (BN_MONT_CTX *)dsa->method_mont_p)) {
        goto err;
    }
    if (!BN_mod(r, r, dsa->q, ctx)) {
        goto err;
    }

    if ((kinv = BN_mod_inverse(NULL, &k, dsa->q, ctx)) == NULL) {
        goto err;
    }

    if (*rp != NULL) {
        BN_clear_free(*rp);
    }
    if (*kinvp != NULL) {
        BN_clear_free(*kinvp);
    }
    *rp = r;
    *kinvp = kinv;
    r = NULL;
    kinv = NULL;
    ret = 1;
    goto end;
err:
    DSAerr(106, 2051);
end:
    if (ctx_in == NULL) {
        BN_CTX_free(ctx);
    }
    if (kinv != NULL) {
        BN_clear_free(kinv);
    }
    if (r != NULL) {
        BN_clear_free(r);
    }
    BN_clear_free(&k);
    return (ret);
}
