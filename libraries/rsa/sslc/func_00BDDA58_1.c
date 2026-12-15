// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > rsa > sslc > func_00BDDA58_1.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_STORE_CTX_get_ex_data: reads a value from a store context's extra data (offset 0x2c).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDA58.c. */

#include "http/types_5.h"

extern s32 CRYPTO_get_ex_data(void *, s32, s8 *);

// src: PES6 src/overlays/https/func_00BDDA58.c func_00BDDA58
s32 X509_STORE_CTX_get_ex_data(s32 context, s32 index, s8 *value) {
    return CRYPTO_get_ex_data((context + 0x2C), index, value);
}
