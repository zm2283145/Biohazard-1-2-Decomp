// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCC9F8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl3_put_cipher_by_char: writes the two wire bytes of an SSL 3 cipher; 0 for another protocol's.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC9F8.c. */

#include "http/ssleay_091b_types.h"

// src: PES6 src/overlays/https/func_00BCC9F8.c func_00BCC9F8
int ssl3_put_cipher_by_char(SSL_CIPHER *c, unsigned char *p) {
    long l;
    if (p != 0) {
        l = c->id;
        if ((l & 0xff000000) != 0x03000000) {
            return 0;
        }
        p[0] = ((unsigned char)(l >> 8L)) & 0xFF;
        p[1] = ((unsigned char)l) & 0xFF;
    }
    return 2;
}
