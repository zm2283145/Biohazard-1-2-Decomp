// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > pk_rsa_privdec.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_rsa_privdec.c).
   pk_rsa_private_decrypt_sslc: the private key operation by CRT and the removal of the padding. */

#include "rcom/pk_rsa_impl.h"
#include "rcom/bn_me.h"

/*
 * pk_rsa_private_decrypt_sslc and pk_rsa_public_encrypt_sslc.
 */
/* opFn of the RSA method for op 2: the exponentiation with the private key goes through
 * pk_rsa_crt_sslc; the padding is removed by padMeth->privUnpadFn into a local length, copied to
 * *outLenPtr afterwards. */
// src: OPENBN ref/rcom-1.1.0/pk_rsa_privdec.c pk_rsa_private_decrypt_sslc
int pk_rsa_private_decrypt_sslc(PK_CTX *ctxArg, int op, void *outBuf, int *outLenPtr, int bufCap, void *in, int inLen,
                                int padFlags) {
    int ret;
    RsaImpl *rsa;
    int modLen;
    int tmp;
    BIGNUM bnIn;
    BIGNUM bnOut;

    ret = 1;

    if (op != 2) {
        return 2;
    }

    BN_init(&bnIn);
    BN_init(&bnOut);

    rsa = ctxArg->impl;

    modLen = (BN_num_bits(&rsa->n) + 7) / 8;

    if ((unsigned int)bufCap < (unsigned int)modLen) {
        ret = 1;
        goto done;
    }
    if ((unsigned int)inLen > (unsigned int)modLen) {
        ret = 3;
        goto done;
    }

    BN_bin2bn(in, inLen, &bnIn);

    if ((tmp = pk_rsa_crt_sslc(&bnOut, &bnIn, rsa)) != 0) {
        goto done;
    }

    tmp = BN_bn2bin(&bnOut, outBuf);

    tmp = rsa->padMeth->privUnpadFn(outBuf, &modLen, outBuf, tmp, modLen, padFlags);
    if (tmp != 0) {
        goto done;
    }
    *outLenPtr = modLen;
    ret = 0;

done:
    BN_free(&bnOut);
    BN_free(&bnIn);

    return ret;
}
