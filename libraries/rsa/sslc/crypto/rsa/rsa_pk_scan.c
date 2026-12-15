// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > rsa > rsa_pk_scan.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (rsa_pk.c).
   RSA_dup: a copy of an RSA object's values and extra record. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "rcom/r_eitems.h"
#include "rcom/pk_int.h"
#include "ssl/crypto/rsa/rsa_2.h"
#include "rcom/rsa_int.h"

// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_pk.c RSA_dup
#line 18

RSA *RSA_dup(RSA *r) {
    RSA *ret = 0;

    ret = RSA_new_meth(r->meth);
    if (ret == 0) {
        goto err;
    }

    if (!R_EITEMS_dup(ret->eitems, r->eitems, 18)) {
        goto err;
    }

    if (r->extra_buf != 0) {
        ret->extra_buf = (RSA_EXTRA *)R_malloc(12);
        if (ret->extra_buf == 0) {
            goto err;
        }
        ret->extra_buf->unk_00 = r->extra_buf->unk_00;
        ret->extra_buf->unk_04 = r->extra_buf->unk_04;
        ret->extra_buf->unk_08 = r->extra_buf->unk_08;
    }
    return ret;

err:
    if (ret != 0) {
        RSA_free(ret);
    }
    return 0;
}
