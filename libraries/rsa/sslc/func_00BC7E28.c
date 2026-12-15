// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BC7E28.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl23_get_cipher: cipher u of the combined list, SSL 3's first.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7E28.c. */

#include "http/ssleay_091b_types.h"

extern SSL_CIPHER *ssl2_get_cipher(unsigned int u);

extern int ssl3_num_ciphers(void);

extern SSL_CIPHER *ssl3_get_cipher(unsigned int u);

// src: PES6 src/overlays/https/func_00BC7E28.c func_00BC7E28
SSL_CIPHER *ssl23_get_cipher(unsigned int u) {
    unsigned int uu = ssl3_num_ciphers();
    if (u < uu) {
        return ssl3_get_cipher(u);
    } else {
        return ssl2_get_cipher(u - uu);
    }
}
