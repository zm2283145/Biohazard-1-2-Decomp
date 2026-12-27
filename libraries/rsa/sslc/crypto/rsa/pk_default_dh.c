// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > crypto > rsa > pk_default_dh.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (pk_default_dh.c).
   DH_new and DH_set_default_meth: new objects take the method the installed hook returns. */

/* the donor headers' and sources' names for these */
#define dh_default_meth_hook D_00716780
#include <stdio.h>
#include "rcom/pk_int.h"
#include "ssl/crypto/dh/dh.h"

extern PK_METH *(*dh_default_meth_hook)(void);

PK_METH *(*D_00716780)(void) = (PK_METH *(*)(void))PK_METH_dh;

// src: OPENBN ref/sslc-2.1.0/crypto/rsa/pk_default_dh.c DH_new
DH *DH_new(void) {
    return DH_new_meth((*dh_default_meth_hook)());
}

// src: OPENBN ref/sslc-2.1.0/crypto/rsa/pk_default_dh.c DH_set_default_meth
void DH_set_default_meth(PK_METH *(*fn)(void)) {
    dh_default_meth_hook = fn;
}
