// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCEE70.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_do_handshake: runs the handshake when one is pending, checking for renegotiation first.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCEE70.c. */

#include "nethttp/sslc/err.h"

typedef struct ssl_st SSL;

typedef struct ssl_method_st {
    unsigned char reserved_00[44];
    int (*ssl_renegotiate_check)(SSL *s);
    unsigned char reserved_30[44];
} SSL_METHOD;

extern struct ssl_st {
    unsigned char reserved_00[8];
    SSL_METHOD *method;
    unsigned char reserved_0c[20];
    int (*handshake_func)();
    unsigned char reserved_24[204];
};

extern int SSL_state(SSL *ssl);

// src: PES6 src/overlays/https/func_00BCEE70.c func_00BCEE70
int SSL_do_handshake(SSL *s) {
    int ret = 1;
    if (s->handshake_func == ((void *)0)) {
        ERR_put_error(20, 180, 144, (void *)0, 0);
        return -1;
    }
    s->method->ssl_renegotiate_check(s);
    if ((SSL_state(s) & (0x1000 | 0x2000)) || (SSL_state(s) & 0x4000)) {
        ret = s->handshake_func(s);
    }
    return ret;
}
