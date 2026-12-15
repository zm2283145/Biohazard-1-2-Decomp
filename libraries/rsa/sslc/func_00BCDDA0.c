// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCDDA0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSL_shutdown.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCDDA0.c. */

#include "http/m2c.h"
#include "nethttp/sslc/ssl_obj.h"

extern s32 SSL_state(void *);

// src: PES6 src/overlays/https/func_00BCDDA0.c func_00BCDDA0
u32 SSL_shutdown(s32 ssl) {
    if (ssl != 0) {
        if (!(SSL_state((void *)ssl) & 0x3000) || (((SslcConn *)ssl)->options & 0x40000)) {
            return ((SslcConn *)ssl)->method->ssl_shutdown(ssl);
        }
        return 1;
    }
    return 1;
}
