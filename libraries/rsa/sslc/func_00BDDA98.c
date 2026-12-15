// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDDA98.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_STORE_CTX_new: allocates a store context without clearing it.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDA98.c. */

#include "http/m2c.h"

extern void ERR_put_error(s32, s32, s32, s32, s32);

s32 R_malloc(M2C_UNK);

// src: PES6 src/overlays/https/func_00BDDA98.c func_00BDDA98
s32 X509_STORE_CTX_new(void) {
    s32 context;

    context = R_malloc(0x34);
    if (context == 0) {
        ERR_put_error(0xB, 0xEA, 0x21, 0, 0);
    }
    return context;
}
