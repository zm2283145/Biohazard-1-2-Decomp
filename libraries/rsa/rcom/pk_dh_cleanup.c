// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > pk_dh_cleanup.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_dh_cleanup.c).
   pk_dh_sslc_cleanup: frees the Diffie-Hellman implementation record. */

#include "rcom/pk_dh_impl_2.h"

// src: OPENBN ref/rcom-1.1.0/pk_dh_cleanup.c pk_dh_sslc_cleanup
#line 7

int pk_dh_sslc_cleanup(PK_CTX *ctxArg) {
    DhImpl *dh;

    if (ctxArg->impl == 0) {
        return 0;
    }
    dh = ctxArg->impl;
    BN_free(&dh->p);
    BN_free(&dh->g);
    BN_free(&dh->pubKey);
    BN_free(&dh->privKey);
    if (dh->modExpCtx != 0) {
        BN_ME_CTX_free(dh->modExpCtx);
    }
    R_free(dh);
    return 0;
}
