// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > pk_scan.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk.c).
   PK_CTX_set: sets a PK context's method and runs its init function. */

#include "rcom/pk_int.h"
#include "rcom/r_eitem.h"
#include "rcom/r_eitems.h"

// src: OPENBN ref/rcom-1.1.0/pk.c PK_CTX_set
int PK_CTX_set(PK_CTX *ctxArg, PK_METH *methods, void *eitems, void *unused4, void *unused5) {
    ctxArg->methods = methods;
    return (*methods->initFn)(ctxArg, eitems, unused4, unused5);
}
