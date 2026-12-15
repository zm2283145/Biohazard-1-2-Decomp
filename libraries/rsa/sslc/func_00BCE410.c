// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCE410.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_SESSION_cmp: sessions are equal when version and identifier match.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE410.c. */

#include "http/ssl_records.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
int memcmp_call(const void *, const void *, size_t) __asm__("memcmp");

extern int memcmp_call(const void *, const void *, size_t);

// src: PES6 src/overlays/https/func_00BCE410.c func_00BCE410
int SSL_SESSION_cmp(SSL_SESSION *a, SSL_SESSION *b) {
    if (a->ssl_version != b->ssl_version) {
        return 1;
    }
    if (a->session_id_length != b->session_id_length) {
        return 1;
    }
    return memcmp_call(a->session_id, b->session_id, a->session_id_length);
}
