// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BC7EE0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl23_put_cipher_by_char: writes a cipher's three wire bytes and returns 3.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7EE0.c. */

#include "http/ssleay_091b_types.h"

// src: PES6 src/overlays/https/func_00BC7EE0.c func_00BC7EE0
int ssl23_put_cipher_by_char(SSL_CIPHER *c, unsigned char *p) {
    long l;
    if (p != 0) {
        l = c->id;
        p[0] = ((unsigned char)(l >> 16L)) & 0xFF;
        p[1] = ((unsigned char)(l >> 8L)) & 0xFF;
        p[2] = ((unsigned char)l) & 0xFF;
    }
    return 3;
}
