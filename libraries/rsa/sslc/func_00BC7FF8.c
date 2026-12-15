// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BC7FF8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl23_write: while the connection is still negotiating, completes the handshake and then writes.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7FF8.c. */

#include "nethttp/sslc/err.h"

extern int *__errno(void);

typedef struct ssl_st SSL;

extern struct ssl_st {
    unsigned char reserved_00[28];
    int in_handshake;
    int (*handshake_func)();
    unsigned char reserved_24[204];
};

extern int SSL_write(SSL *ssl, const char *buf, int num);

extern int SSL_state(SSL *ssl);

extern int ssl_undefined_function(SSL *s);

// src: PES6 src/overlays/https/func_00BC7FF8.c func_00BC7FF8
int ssl23_write(SSL *s, const char *buf, int len) {
    int n;
    *__errno() = 0;
    if ((SSL_state(s) & (0x1000 | 0x2000)) && (!s->in_handshake)) {
        if (!s->handshake_func) {
            ERR_put_error(20, 121, 1101, 0, 0);
            return -1;
        }
        n = s->handshake_func(s);
        if (n < 0) {
            return n;
        }
        if (n == 0) {
            ERR_put_error(20, 121, 229, 0, 0);
            return -1;
        }
        return SSL_write(s, buf, len);
    } else {
        ssl_undefined_function(s);
        return -1;
    }
}
