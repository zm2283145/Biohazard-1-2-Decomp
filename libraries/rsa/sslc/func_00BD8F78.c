// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD8F78.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSL_SESSION_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8F78.c. */

#include "http/m2c.h"
#include "nethttp/sslc/session.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
M2C_UNK memset_call(void *, M2C_UNK, M2C_UNK) __asm__("memset");

M2C_UNK SSLCERT_free(s32);

M2C_UNK CRYPTO_free_ex_data(s32, void *, s32);

s32 R_locked_add(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

M2C_UNK R_free(void *);

M2C_UNK R_time_free(s32);

M2C_UNK ssl_cert_free(s32);

M2C_UNK sk_free(s32);

extern s32 D_0071994C;

extern char D_0071F558[];

// src: PES6 src/overlays/https/func_00BD8F78.c func_00BD8F78
void SSL_SESSION_free(void *session) {
    s32 startTime;
    s32 sessCert;
    s32 peer;
    s32 ciphers;

    if (R_locked_add(session + 0x98, -1, 0xE, ((void *)D_0071F558), 0x172) <= 0) {
        CRYPTO_free_ex_data(D_0071994C, session, session + 0xBC);
        memset_call(session + 8, 0, 8);
        memset_call(session + 0x14, 0, 0x30);
        memset_call(session + 0x48, 0, 0x20);
        startTime = ((SslcSession *)session)->time;
        if (startTime != 0) {
            R_time_free(startTime);
        }
        sessCert = ((SslcSession *)session)->sess_cert;
        if (sessCert != 0) {
            ssl_cert_free(sessCert);
        }
        peer = ((SslcSession *)session)->peer;
        if (peer != 0) {
            SSLCERT_free(peer);
        }
        ciphers = ((SslcSession *)session)->ciphers;
        if (ciphers != 0) {
            sk_free(ciphers);
        }
        memset_call(session, 0, 0xD0);
        R_free(session);
    }
}
