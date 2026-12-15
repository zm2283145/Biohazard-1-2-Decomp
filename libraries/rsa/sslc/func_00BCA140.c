// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCA140.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: ssl2_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCA140.c. */

#include "http/m2c.h"
#include "nethttp/sslc/ssl_obj.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
s32 memset_call(s32 *, s32, s32) __asm__("memset");

extern s32 memset_call(s32 *, s32, s32);

M2C_UNK R_free(s32 *);

// src: PES6 src/overlays/https/func_00BCA140.c func_00BCA140
void ssl2_free(void *ssl) {
    s32 *buffer30;
    s32 *buffer34;
    s32 *state;

    state = (s32 *)((SslcConn *)ssl)->s2;
    buffer30 = ((SslcSsl2State *)state)->unk_30;
    if (buffer30 != NULL) {
        R_free(buffer30);
    }
    buffer34 = ((SslcSsl2State *)state)->unk_34;
    if (buffer34 != NULL) {
        R_free(buffer34);
    }
    memset_call(state, 0, 0x130);
    R_free(state);
    ((SslcConn *)ssl)->s2 = NULL;
}
