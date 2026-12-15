// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCA090.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl2_get_cipher: entry u of the SSL 2 cipher table (8 entries of 0x28 bytes, stored in reverse order), or null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCA090.c. */

#include "http/m2c.h"

extern char D_00718A20[];

// src: PES6 src/overlays/https/func_00BCA090.c func_00BCA090
void *ssl2_get_cipher(u32 index) {
    if (index < 8U) {
        return ((7 - index) * 0x28) + ((void *)D_00718A20);
    }
    return NULL;
}
