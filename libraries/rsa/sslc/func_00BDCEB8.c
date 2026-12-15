// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDCEB8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_get_notBefore_buf: prints a certificate's start time into a buffer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDCEB8.c. */

#include "http/m2c.h"

s32 BIO_new(s32);

M2C_UNK BIO_free(s32);

M2C_UNK BIO_gets(s32, s8 *, s32);

extern s32 *BIO_s_mem(void);

s32 ASN1_UTCTIME_print(s32, s32);

s32 X509_get_notBefore(s32);

// src: PES6 src/overlays/https/func_00BDCEB8.c func_00BDCEB8
s8 *X509_get_notBefore_buf(s32 cert, s8 *buffer, s32 size) {
    s32 bio;

    *buffer = 0;
    bio = BIO_new(BIO_s_mem());
    if (bio != 0) {
        if (ASN1_UTCTIME_print(bio, X509_get_notBefore(cert)) != 0) {
            BIO_gets(bio, buffer, size);
            BIO_free(bio);
            return buffer;
        }
        BIO_free(bio);
        return NULL;
    }
    return NULL;
}
