// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCC150.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl3_get_cipher: entry u of the SSL 3 cipher table (35 entries of 0x28 bytes, stored in reverse order), or null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC150.c. */

#include "http/m2c.h"

extern char D_00718C38[];

// src: PES6 src/overlays/https/func_00BCC150.c func_00BCC150
void *ssl3_get_cipher(u32 index) {
    if (index < 0x23U) {
        return ((0x22 - index) * 0x28) + ((void *)D_00718C38);
    }
    return NULL;
}
