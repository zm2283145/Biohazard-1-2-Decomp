// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCDD00.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_read: reads through the protocol's method unless a shutdown has been received.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCDD00.c. */

#include "http/ssl_records.h"

// src: PES6 src/overlays/https/func_00BCDD00.c func_00BCDD00
int SSL_read(SSL *s, char *buf, int num) {
    if (s->shutdown & 2) {
        s->rwstate = 1;
        return 0;
    }
    return s->method->ssl_read(s, buf, num);
}
