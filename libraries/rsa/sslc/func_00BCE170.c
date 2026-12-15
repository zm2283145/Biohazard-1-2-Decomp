// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCE170.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSL_get_ciphers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE170.c. */

#include "http/m2c.h"
#include "nethttp/sslc/ssl_obj.h"

// src: PES6 src/overlays/https/func_00BCE170.c func_00BCE170
s32 SSL_get_ciphers(void *ssl) {
    s32 ciphers;
    void *ctx;

    if ((ssl == NULL) || (ciphers = ((SslcConn *)ssl)->cipher_list, (ciphers == 0))) {
        ctx = ((SslcConn *)ssl)->ctx;
        ciphers = 0;
        if (ctx != NULL) {
            ciphers = ((SslcSslCtx *)ctx)->cipher_list;
        }
    }
    return ciphers;
}
