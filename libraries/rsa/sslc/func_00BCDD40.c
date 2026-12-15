// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCDD40.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_write: writes through the protocol's method; fails once a shutdown has been sent.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCDD40.c. */

#include "nethttp/sslc/err.h"

typedef struct ssl_method_st {
    unsigned char reserved_00[32];
    int (*ssl_write)();
    unsigned char reserved_24[52];
} SSL_METHOD;

typedef struct ssl_st {
    unsigned char reserved_00[8];
    SSL_METHOD *method;
    unsigned char reserved_0c[12];
    int rwstate;
    unsigned char reserved_1c[16];
    int shutdown;
    unsigned char reserved_30[152];
} SSL;

// src: PES6 src/overlays/https/func_00BCDD40.c func_00BCDD40
int SSL_write(SSL *s, char *buf, int num) {
    if (s->shutdown & 1) {
        s->rwstate = 1;
        ERR_put_error(20, 209, 207, (void *)0, 0);
        return -1;
    }
    return s->method->ssl_write(s, buf, num);
}
