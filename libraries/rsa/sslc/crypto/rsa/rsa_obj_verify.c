// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > rsa > rsa_obj_verify.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (rsa_obj_verify.c).
   RSA_verify: decrypts a signature with the public key and compares its tail with the digest. */

#include <string.h>
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "rcom/r_eitems.h"
#include "rcom/pk_int.h"
#include "ssl/crypto/rsa/rsa_2.h"
#include "rcom/rsa_int.h"

// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj_verify.c RSA_verify
#line 14

/* @bug: only the last m_len bytes of the decrypted block are compared; the type argument and the algorithm
   identifier before the digest are never checked. */
int RSA_verify(int type, unsigned char *m, unsigned int m_len, unsigned char *sigbuf, unsigned int siglen, RSA *rsa) {
    int result = 0;
    int itemLen2;
    unsigned char *buf = 0;
    void *ctx = 0;
    R_EITEM *item = 0;
    int itemLen = 0;

    ctx = rsa_get_pk_ctx(rsa);
    if (ctx == 0) {
        goto end;
    }

    if (R_EITEMS_find_item(rsa->eitems, 16, 16, &itemLen, &item, 0) != 0) {
        goto end;
    }

    if (item == 0) {
        goto end;
    }

    itemLen2 = item->length;
    if ((buf = R_malloc(itemLen2)) == 0) {
        goto end;
    }

    if (PK_pub_dec(ctx, buf, &itemLen2, (void *)itemLen2, sigbuf, (void *)siglen, 0) != 0) {
        goto end;
    }

    if ((m_len != 0) && ((unsigned int)itemLen2 > m_len) && (memcmp(m, (char *)buf + (itemLen2 - m_len), m_len) == 0)) {
        result = 1;
    } else {
        result = 0;
    }

end:
    if (buf != 0) {
        R_free(buf);
    }
    return result;
}
