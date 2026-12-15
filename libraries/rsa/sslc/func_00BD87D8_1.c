// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > rsa > sslc > func_00BD87D8_1.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_SESSION_get_ex_data: reads a value from a session's extra data (offset 0xbc).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD87D8.c. */

#include "http/types_5.h"

extern s32 CRYPTO_get_ex_data(void *, s32, s8 *);

// src: PES6 src/overlays/https/func_00BD87D8.c func_00BD87D8
s32 SSL_SESSION_get_ex_data(s32 session, s32 index, s8 *value) {
    return CRYPTO_get_ex_data((session + 0xBC), index, value);
}
