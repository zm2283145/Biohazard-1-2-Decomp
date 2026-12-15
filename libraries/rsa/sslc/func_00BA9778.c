// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA9778.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   scefd_read: reads from the descriptor with sceRead and sets the retry flag for a temporary failure. */

/* the shared headers below still use these donor placeholders */
#define func_0010AD30 sceRead
#define func_001C1AE8 __errno
#define func_00BA28D8 BIO_set_retry_read
#define func_00BA2910 BIO_clear_retry_flags
#define func_00BD7168 SIO_fd_should_retry
#include "http/bio_io.h"

// src: PES6 src/overlays/https/func_00BA9778.c func_00BA9778
int scefd_read(BIO *bio, char *buffer, int length) {
    int result = 0;

    if (buffer) {
        *__errno() = 0;
        result = sceRead(bio->num, buffer, length);
        BIO_clear_retry_flags(bio);
        if (result <= 0 && SIO_fd_should_retry(result)) {
            BIO_set_retry_read(bio);
        }
    }
    return result;
}
