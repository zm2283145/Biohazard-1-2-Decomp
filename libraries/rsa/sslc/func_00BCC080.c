// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCC080.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: ssl3_init_finished_mac.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC080.c. */

#include "http/m2c.h"
#include "nethttp/sslc/ssl_obj.h"

s32 EVP_DigestInit(s32, s32);

// src: PES6 src/overlays/https/func_00BCC080.c func_00BCC080
s32 ssl3_init_finished_mac(void *ssl) {
    if (EVP_DigestInit(((SslcConn *)ssl)->s3->finish_dgst1, ((SslcConn *)ssl)->ctx->md5) == 0) {
        return 0;
    }
    return EVP_DigestInit(((SslcConn *)ssl)->s3->finish_dgst2, ((SslcConn *)ssl)->ctx->sha1) != 0;
}
