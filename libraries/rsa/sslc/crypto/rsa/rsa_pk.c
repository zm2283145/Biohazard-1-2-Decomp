// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > rsa > rsa_pk.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (rsa_pk.c).
   RSA_flags and rsa_get_pk_ctx, which creates the object's PK context on first use under a lock. */

#define RSA_PK_FILE "./pubkey/rsa/../../pubkey/rsa/rsa_pk.c"
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "rcom/r_eitems.h"
#include "rcom/pk_int.h"
#include "ssl/crypto/rsa/rsa_2.h"
#include "rcom/rsa_int.h"

/* SSL-C: the RSA of the fork keeps its key as an R_EITEMS list and its method as a PK_METH;
 * pk_ctx is created on first use, under the lock. */
/* ---- costruttore/distruttore reali ---- */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_pk.c RSA_flags
int RSA_flags(RSA *r) {
    return (r != 0) ? r->flags : 0;
}

// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_pk.c rsa_get_pk_ctx
void *rsa_get_pk_ctx(RSA *rsa) {
    void *ctx = 0;

    if (rsa->pk_ctx == 0) {
        R_lock_ctrl(9, 9, RSA_PK_FILE, 850);

        if (rsa->pk_ctx != 0) {
            ctx = rsa->pk_ctx;
        } else {
            ctx = PK_CTX_new();
            if (ctx == 0)
                ;
            else if (PK_CTX_set(ctx, rsa->meth, rsa->eitems, 0, 0) != 0) {
                PK_CTX_free(ctx);
                ctx = 0;
            } else {
                rsa->pk_ctx = ctx;
            }
        }

        R_lock_ctrl(10, 9, RSA_PK_FILE, 871);
    } else {
        ctx = rsa->pk_ctx;
    }
    return ctx;
}
