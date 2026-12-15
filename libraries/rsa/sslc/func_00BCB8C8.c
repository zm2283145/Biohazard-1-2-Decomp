// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BCB8C8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl3_cleanup_key_block: wipes and frees the negotiated key block.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCB8C8.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BCB8C8 ssl3_cleanup_key_block
#include "http/ssl_lifetime.h"
#include "nethttp/sslc/mem.h"

extern void *memset(void *, int, unsigned int);

// src: PES6 src/overlays/https/func_00BCB8C8.c func_00BCB8C8
void ssl3_cleanup_key_block(SSL *ssl) {
    if (ssl->s3->keyBlock) {
        memset(ssl->s3->keyBlock, 0, ssl->s3->keyBlockLength);
        R_free(ssl->s3->keyBlock);
        ssl->s3->keyBlock = 0;
    }
    ssl->s3->keyBlockLength = 0;
}
