// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > rsa > rsa_obj_crypt.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (rsa_obj_crypt.c).
   RSA_public_encrypt, RSA_private_encrypt and RSA_public_decrypt through the object's PK context; they return the
   output length or 0. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "rcom/r_eitems.h"
#include "rcom/pk_int.h"
#include "ssl/crypto/rsa/rsa_2.h"
#include "rcom/rsa_int.h"

// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj_crypt.c RSA_public_encrypt
int RSA_public_encrypt(int flen, unsigned char *from, unsigned char *to, RSA *rsa, int padding) {
    int result = 0;
    void *ctx = 0;
    int outLen;
    int padtype = 0;

    if (padding == 2) {
        padtype = 2048;
    }

    ctx = rsa_get_pk_ctx(rsa);
    if (ctx == 0) {
        goto end;
    }

    if (PK_pub_enc(ctx, to, &outLen, (void *)-1, from, (void *)flen, (void *)padtype) != 0) {
        goto end;
    }
    result = outLen;
end:
    return result;
}

// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj_crypt.c RSA_private_encrypt
int RSA_private_encrypt(int flen, unsigned char *from, unsigned char *to, RSA *rsa, int padding) {
    int result = 0;
    void *ctx = 0;
    int outLen;
    int padtype = 0;

    if (padding == 2) {
        padtype = 2048;
    }

    ctx = rsa_get_pk_ctx(rsa);
    if (ctx == 0) {
        goto end;
    }

    if (PK_priv_enc(ctx, to, &outLen, (void *)-1, from, (void *)flen, (void *)padtype) != 0) {
        goto end;
    }
    result = outLen;
end:
    return result;
}

// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj_crypt.c RSA_public_decrypt
int RSA_public_decrypt(int flen, unsigned char *from, unsigned char *to, RSA *rsa, int padding) {
    int result = 0;
    void *ctx = 0;
    int outLen;
    int padtype = 0;

    if (padding == 2) {
        padtype = 2048;
    }

    ctx = rsa_get_pk_ctx(rsa);
    if (ctx == 0) {
        goto end;
    }

    if (PK_pub_dec(ctx, to, &outLen, (void *)-1, from, (void *)flen, (void *)padtype) != 0) {
        goto end;
    }
    result = outLen;
end:
    return result;
}
