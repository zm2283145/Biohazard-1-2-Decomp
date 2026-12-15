// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BC7E78.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl23_get_cipher_by_char: finds a cipher by its three wire bytes among SSL 3's, then SSL 2's.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7E78.c. */

#include "http/ssleay_091b_types.h"

extern SSL_CIPHER *ssl2_get_cipher_by_char(unsigned char *p);

extern SSL_CIPHER *ssl3_get_cipher_by_char(unsigned char *p);

extern int ssl3_num_ciphers(void);

// src: PES6 src/overlays/https/func_00BC7E78.c func_00BC7E78
SSL_CIPHER *ssl23_get_cipher_by_char(unsigned char *p) {
    SSL_CIPHER c;
    SSL_CIPHER *cp;
    unsigned long id;
    int n;
    n = ssl3_num_ciphers();
    id = ((0x03000000 | (((unsigned long)p[0]) << 16L)) | (((unsigned long)p[1]) << 8L)) | ((unsigned long)p[2]);
    c.id = id;
    cp = ssl3_get_cipher_by_char(p);
    if (cp == 0) {
        cp = ssl2_get_cipher_by_char(p);
    }
    return cp;
}
