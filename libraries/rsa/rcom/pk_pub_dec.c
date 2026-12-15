// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > pk_pub_dec.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_pub_dec.c).
   PK_pub_dec: public key decryption through the PK method. */

#include "rcom/pk_int.h"

// src: OPENBN ref/rcom-1.1.0/pk_pub_dec.c PK_pub_dec
int PK_pub_dec(PK_CTX *ctxArg, void *outBuf, void *outLenPtr, void *bufCap, void *in, void *inLen, void *padFlags) {
    return (*ctxArg->methods->opFn)(ctxArg, 4, outBuf, outLenPtr, bufCap, in, inLen, padFlags);
}
