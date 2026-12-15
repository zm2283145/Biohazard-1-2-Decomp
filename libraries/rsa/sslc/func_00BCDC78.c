// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCDC78.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSL_connect.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCDC78.c. */

#include "http/m2c.h"
#include "nethttp/sslc/ssl_obj.h"

extern void ssl_clear_internal(s32, s32);

extern s32 SSL_state(void *);

// src: PES6 src/overlays/https/func_00BCDC78.c func_00BCDC78
void SSL_connect(s32 ssl) {
    if (!(SSL_state((void *)ssl) & 0x3000) || (SSL_state((void *)ssl) & 0x4000)) {
        ssl_clear_internal(ssl, 0);
    }
    ((SslcConn *)ssl)->method->ssl_connect(ssl);
}
