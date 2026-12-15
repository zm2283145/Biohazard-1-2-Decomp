// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > pk.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk.c). The PK layer of RCOM: a public key context
   (PK_CTX) driven through a table of methods (PK_METH). The operations share opFn with an opcode: 1 private encrypt, 3
   public encrypt, 4 public decrypt, 6 phase 2, 10 sign. */

#include "rcom/pk_int.h"
#include "rcom/r_eitem.h"
#include "rcom/r_eitems.h"

// src: OPENBN ref/rcom-1.1.0/pk.c PK_phase1
int PK_phase1(PK_CTX *ctxArg, void *flags) {
    return (*ctxArg->methods->phase1Fn)(ctxArg, 5, 0, flags);
}

// src: OPENBN ref/rcom-1.1.0/pk.c PK_phase2
int PK_phase2(PK_CTX *ctxArg, unsigned char *out, int *outLen, unsigned int outMax, unsigned char *in,
              unsigned int inLen, void *unused) {
    return (*ctxArg->methods->opFn)(ctxArg, 6, out, outLen, outMax, in, inLen, unused);
}
