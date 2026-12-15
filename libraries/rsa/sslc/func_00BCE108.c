// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCE108.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl_cipher_id_cmp: orders two ciphers by identifier.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE108.c. */

#include "http/ssleay_091b_types.h"

// src: PES6 src/overlays/https/func_00BCE108.c func_00BCE108
int ssl_cipher_id_cmp(const SSL_CIPHER *a, const SSL_CIPHER *b) {
    long difference = a->id - b->id;
    if (difference == 0) {
        return 0;
    }
    return difference > 0 ? 1 : -1;
}
