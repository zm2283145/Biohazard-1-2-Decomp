// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAA258.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   sock_read: receives with sceNetGlueRecv and sets the retry flag for a temporary failure. */

/* the shared headers below still use these donor placeholders */
#define func_00BA28D8 BIO_set_retry_read
#define func_00BA2910 BIO_clear_retry_flags
#define func_00BD7200 SIO_sock_should_retry
#define func_00C04080 sceNetGlueRecv
#define func_00C043E8 __sceNetGlueErrnoLoc
#include "http/bio_io.h"

// src: PES6 src/overlays/https/func_00BAA258.c func_00BAA258
int sock_read(BIO *bio, char *buffer, int length) {
    int result = 0;

    if (buffer) {
        *__sceNetGlueErrnoLoc() = 0;
        result = sceNetGlueRecv(bio->num, buffer, length, 0);
        BIO_clear_retry_flags(bio);
        if (result <= 0 && SIO_sock_should_retry(result)) {
            BIO_set_retry_read(bio);
        }
    }
    return result;
}
