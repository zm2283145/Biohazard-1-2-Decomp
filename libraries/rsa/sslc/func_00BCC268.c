// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCC268.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: ssl3_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC268.c. */

#include "http/m2c.h"
#include "http/ssl_lifetime.h"
#include "nethttp/sslc/ssl_obj.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
s32 memset_call(s32 *, s32, s32) __asm__("memset");

extern s32 memset_call(s32 *, s32, s32);

M2C_UNK EVP_MD_CTX_free(s32);

M2C_UNK R_free(s32 *);

// src: PES6 src/overlays/https/func_00BCC268.c func_00BCC268
void ssl3_free(SSL *ssl) {
    s32 *bufferC8;
    s32 *buffer94;
    s32 *bufferAC;
    s32 digest1;
    s32 digest2;

    digest1 = ((SslcConn *)ssl)->s3->finish_dgst1;
    if (digest1 != 0) {
        EVP_MD_CTX_free(digest1);
    }
    digest2 = ((SslcConn *)ssl)->s3->finish_dgst2;
    if (digest2 != 0) {
        EVP_MD_CTX_free(digest2);
    }
    buffer94 = ((SslcConn *)ssl)->s3->unk_94;
    if (buffer94 != NULL) {
        R_free(buffer94);
    }
    bufferAC = ((SslcConn *)ssl)->s3->unk_AC;
    if (bufferAC != NULL) {
        R_free(bufferAC);
    }
    bufferC8 = ((SslcConn *)ssl)->s3->unk_C8;
    if (bufferC8 != NULL) {
        R_free(bufferC8);
    }
    ssl3_tmp_free(ssl);
    memset_call((s32 *)((SslcConn *)ssl)->s3, 0, 0x198);
    R_free((s32 *)((SslcConn *)ssl)->s3);
    ((SslcConn *)ssl)->s3 = NULL;
}
