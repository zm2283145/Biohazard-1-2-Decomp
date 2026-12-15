// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCE3E0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_SESSION_hash: hashes a session by the first four bytes of its identifier.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE3E0.c. */

#include "http/ssl_records.h"

// src: PES6 src/overlays/https/func_00BCE3E0.c func_00BCE3E0
unsigned long SSL_SESSION_hash(SSL_SESSION *a) {
    unsigned long l;
    l = ((((unsigned long)((unsigned int)a->session_id[0])) | (((unsigned int)a->session_id[1]) << 8L)) |
         (((unsigned long)a->session_id[2]) << 16L)) |
        (((unsigned long)a->session_id[3]) << 24L);
    return l;
}
