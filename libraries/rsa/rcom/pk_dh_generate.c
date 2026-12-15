// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > pk_dh_generate.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_dh_generate.c).
   pk_dh_sslc_generate_key: picks a private value and computes the public one. */

#include "nethttp/rcom-1.1.0/pk_dh_impl.h"

// src: OPENBN ref/rcom-1.1.0/pk_dh_generate.c pk_dh_sslc_generate_key
int pk_dh_sslc_generate_key(PK_CTX *ctxArg, int op, void *unusedA, int flags) {
    int ret;
    DhImpl *dh;
    BN_CTX *ctx;

    ret = 1;
    ctx = 0;

    if (op != 5) {
        return 2;
    }

    if ((ctx = BN_CTX_new()) == 0) {
        return 1;
    }

    dh = ctxArg->impl;

    if (!(dh->flags & 0x1)) {
        ret = 3;
        goto done;
    }

    if (dh->rng == 0) {
        ret = 4;
        goto done;
    }

    if (!(flags & 1) || !(dh->flags & 0x4)) {
        BN_rand(&dh->privKey, dh->rng, dh->privBits, 1, 0);
    }

    ret = BN_ME_CTX_mod_exp(dh->modExpCtx, &dh->pubKey, &dh->g, &dh->privKey, 0, ctx);
    if (ret != 0) {
    } else {
        dh->flags = dh->flags | 0x6;
        ret = 0;
    }

done:
    if (ctx != 0) {
        BN_CTX_free(ctx);
    }

    return ret;
}
