// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAA2F8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   sock_write: sends with sceNetGlueSend and sets the retry flag for a temporary failure. */

/* the shared headers below still use these donor placeholders */
#define func_00BA28E8 BIO_set_retry_write
#define func_00BA2910 BIO_clear_retry_flags
#define func_00BD7200 SIO_sock_should_retry
#define func_00C03F20 sceNetGlueSend
#define func_00C043E8 __sceNetGlueErrnoLoc
#include "http/bio_io.h"

// src: PES6 src/overlays/https/func_00BAA2F8.c func_00BAA2F8
int sock_write(BIO *bio, const char *buffer, int length) {
    int result = 0;

    *__sceNetGlueErrnoLoc() = 0;
    result = sceNetGlueSend(bio->num, buffer, length, 0);
    BIO_clear_retry_flags(bio);
    if (result <= 0 && SIO_sock_should_retry(result)) {
        BIO_set_retry_write(bio);
    }
    return result;
}
