// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDB388.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   tls1_new: builds SSL 3 connection state and applies the TLS 1 method's clear.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDB388.c. */

#include "http/ssl_records.h"

extern int ssl3_new(SSL *s);

// src: PES6 src/overlays/https/func_00BDB388.c func_00BDB388
int tls1_new(SSL *s) {
    if (!ssl3_new(s)) {
        return 0;
    }
    s->method->ssl_clear(s);
    return 1;
}
