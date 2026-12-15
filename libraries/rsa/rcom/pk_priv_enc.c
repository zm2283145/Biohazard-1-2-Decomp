// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > pk_priv_enc.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_priv_enc.c).
   PK_priv_enc: private key encryption through the PK method. */

#include "rcom/pk_int.h"

// src: OPENBN ref/rcom-1.1.0/pk_priv_enc.c PK_priv_enc
int PK_priv_enc(PK_CTX *ctxArg, void *outBuf, void *outLenPtr, void *bufCap, void *in, void *inLen, void *padFlags) {
    return (*ctxArg->methods->opFn)(ctxArg, 1, outBuf, outLenPtr, bufCap, in, inLen, padFlags);
}
