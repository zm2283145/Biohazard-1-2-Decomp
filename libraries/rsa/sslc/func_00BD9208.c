// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD9208.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSL_SESSION_get_time.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9208.c. */

#include "http/m2c.h"
#include "nethttp/sslc/session.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
M2C_UNK memcpy_call(s32, s32, s32) __asm__("memcpy");

extern s32 R_time_size(void);

// src: PES6 src/overlays/https/func_00BD9208.c func_00BD9208
s32 SSL_SESSION_get_time(void *session, s32 out) {
    s32 stored;

    if ((session == NULL) || (out == 0)) {
        return 0;
    }
    stored = ((SslcSession *)session)->time;
    memcpy_call(out, stored, R_time_size());
    return out;
}
