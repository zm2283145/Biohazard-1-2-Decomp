// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > rsa > sslc > func_00BCC0D8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl3_finish_mac: adds a handshake message to both running digests.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC0D8.c. */

#include "http/types_5.h"

typedef struct {
    u8 reserved00[0xf8];
    void *md5, *sha1;
} SSL3State;

typedef struct {
    u8 reserved00[0x54];
    SSL3State *s3;
} SSL;

extern void EVP_DigestUpdate(void *, const void *, u32);

// src: PES6 src/overlays/https/func_00BCC0D8.c func_00BCC0D8
void ssl3_finish_mac(SSL *s, const void *message, u32 length) {
    EVP_DigestUpdate(s->s3->md5, message, length);
    EVP_DigestUpdate(s->s3->sha1, message, length);
}
