// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > pk_rsa_privdec_scan.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_rsa_privdec.c).
   pk_rsa_public_encrypt_sslc: pads the input, raises it to the public exponent and left pads the result. */

#include "rcom/pk_rsa_impl.h"
#include "rcom/bn_me.h"

/* opFn of the RSA method for op 3: pads the input with padMeth->padFn into outBuf, exponentiates it
 * with the public context and pads the result on the left with zeros. */
// src: OPENBN ref/rcom-1.1.0/pk_rsa_privdec.c pk_rsa_public_encrypt_sslc
int pk_rsa_public_encrypt_sslc(PK_CTX *ctxArg, int op, void *outBuf, int *outLenPtr, int bufCap, void *in, int inLen,
                               int padFlags) {
    int ret;
    RsaImpl *rsa;
    int modLen;
    int tmp;
    int n;
    BIGNUM bnIn;
    BIGNUM bnOut;
    BN_CTX *ctx;

    ret = 1;
    ctx = 0;

    if (op != 3) {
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
        ret = 1;
        goto done;
    }

    if ((ret = rsa->padMeth->padFn(rsa->rng, outBuf, modLen, in, inLen, padFlags)) != 0) {
        goto done;
    }

    if (BN_bin2bn(outBuf, modLen, &bnIn) == 0) {
        goto done;
    }

    if ((ctx = BN_CTX_new()) == 0) {
        ret = 1;
        goto done;
    }

    ctx->surrender = rsa->surrender;

    if ((ret = BN_ME_CTX_mod_exp(rsa->modExpCtx, &bnOut, &bnIn, 0, 0, ctx)) != 0) {
        goto done;
    }

    n = (BN_num_bits(&bnOut) + 7) / 8;
    tmp = BN_bn2bin(&bnOut, (char *)outBuf + (modLen - n));
    if (n > modLen) {
        goto done;
    }

    for (tmp = 0; tmp < modLen - n; tmp++) {
        ((unsigned char *)outBuf)[tmp] = 0;
    }

    *outLenPtr = modLen;
    ret = 0;

done:
    if (ctx != 0) {
        BN_CTX_free(ctx);
    }
    BN_free(&bnOut);
    BN_free(&bnIn);

    return ret;
}
