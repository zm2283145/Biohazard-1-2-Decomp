// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > crypto > rsa > rsa_obj_sign.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (rsa_obj_sign.c).
   RSA_sign: wraps a digest in a DigestInfo for its type and signs it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "rcom/r_eitems.h"
#include "rcom/pk_int.h"
#include "ssl/crypto/rsa/rsa_2.h"
#include "rcom/rsa_int.h"



extern char D_0071D7E8[];

char D_0071D7D0[16] = {
    42, -122, 72, -122, -9, 13, 2, 5, 0, 0, 0, 0, 0, 0, 0, 0,
};

char D_0071D7E0[16] = {
    43, 14, 3, 2, 18, 0, 0, 0, 43, 14, 3, 2, 26, 0, 0, 0,
};

char D_0071D7F0[16] = {
    42, -122, 72, -122, -9, 13, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0,
};

char D_0071D800[8] = {
    43, 36, 3, 2, 1, 0, 0, 0,
};

/* RSA_sign: maps the digest NID to its OID, then PK_encode_pkcs1_digest and PK_sign. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj_sign.c RSA_sign
int RSA_sign(int type, unsigned char *m, unsigned int m_len, unsigned char *sigret, unsigned int *siglen, RSA *rsa) {
    int result = -1;
    int info;
    int encLen;
    void *ctx = 0;
    void *algOid = 0;

    ctx = rsa_get_pk_ctx(rsa);
    if (ctx == 0) {
        goto end;
    }

    if (PK_get_info(ctx, 259, 0, &info) != 0) {
        goto end;
    }

    switch (type) {
    case 4:
        algOid = D_0071D7D0 /* "\x2a\x86\x48\x86\xf7\x0d\x02\x05" */;
        break;
    case 41:
        algOid = D_0071D7E0 /* "\x2b\x0e\x03\x02\x12" */;
        break;
    case 64:
        algOid = D_0071D7E8 /* "\x2b\x0e\x03\x02\x1a" */;
        break;
    case 3:
        algOid = D_0071D7F0 /* "\x2a\x86\x48\x86\xf7\x0d\x02\x02" */;
        break;
    case 117:
        algOid = D_0071D800 /* "\x2b\x24\x03\x02\x01" */;
        break;
    default:
        goto end;
    }

    PK_encode_pkcs1_digest(sigret, &encLen, 10000, algOid, m, m_len);

    if (PK_sign(ctx, sigret, siglen, (void *)info, sigret, (void *)encLen, 0) != 0) {
        goto end;
    }
    result = info;

end:
    return result;
}
