// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BCA1B0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl2_clear: resets an SSL 2 connection's state, keeping its two buffers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCA1B0.c. */

#include "http/ssl_lifetime.h"

extern void *memset(void *, int, u32);

// src: PES6 src/overlays/https/func_00BCA1B0.c func_00BCA1B0
void ssl2_clear(SSL *ssl) {
    SSL2_CTX *state = ssl->s2;
    u8 *readBuffer = state->rbuf, *writeBuffer = state->wbuf;
    memset(state, 0, sizeof(*state));
    state->wbuf = writeBuffer;
    state->rbuf = readBuffer;
    state->clear_text = 1;
    ssl->packet = readBuffer;
    ssl->version = 2;
    ssl->packetLength = 0;
    ssl->s2->wlength = 0;
}
