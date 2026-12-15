// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCE138.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl_cipher_ptr_id_cmp: the same ordering for a stack of cipher pointers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE138.c. */

#include "http/ssleay_091b_types.h"

// src: PES6 src/overlays/https/func_00BCE138.c func_00BCE138
int ssl_cipher_ptr_id_cmp(SSL_CIPHER **ap, SSL_CIPHER **bp) {
    long l;
    l = (*ap)->id - (*bp)->id;
    if (l == 0L) {
        return 0;
    } else {
        return (l > 0) ? (1) : (-1);
    }
}
