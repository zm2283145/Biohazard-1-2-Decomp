// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > pk_get_info.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_get_info.c).
   PK_get_info: asks the PK method for a property. */

#include "rcom/pk_int.h"

// src: OPENBN ref/rcom-1.1.0/pk_get_info.c PK_get_info
int PK_get_info(PK_CTX *ctxArg, int type, void *which, void *out) {
    return (*ctxArg->methods->getInfoFn)(ctxArg, type, which, out);
}
