// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > pk_dh_compute.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_dh_compute.c). pk_dh_sslc_compute_key,
   pk_dh_sslc_final and pk_dh_sslc_get. */

#include "rcom/pk_dh_impl_2.h"

/* The final slot of the DH method: returns pubKey, padded on the left with zeros to the length of
 * p. */
// src: OPENBN ref/rcom-1.1.0/pk_dh_compute.c pk_dh_sslc_final
int pk_dh_sslc_final(PK_CTX *ctxArg, int op, void *outBuf, int *outLenPtr) {
    DhImpl *dh;
    int pubLen;
    int padLen;
    int pLen;

    if (op != 8) {
        return 2;
    }

    dh = ctxArg->impl;
    if (!(dh->flags & 0x2)) {
        return 3;
    }

    pLen = (BN_num_bits(&dh->p) + 7) / 8;
    pubLen = (BN_num_bits(&dh->pubKey) + 7) / 8;
    padLen = pLen - pubLen;

    if (outBuf != 0) {
        if (padLen != 0) {
            memset(outBuf, 0, padLen);
        }
        *outLenPtr = BN_bn2bin(&dh->pubKey, (char *)outBuf + padLen) + padLen;
    } else {
        *outLenPtr = pubLen + padLen;
    }

    return 0;
}
