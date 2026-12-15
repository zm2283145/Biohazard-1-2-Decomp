// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA9720.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   scefd_free: the file-descriptor BIO's destructor; closes the descriptor with sceClose when the BIO owns it. */

/* the shared headers below still use these donor placeholders */
#define func_0010A978 sceClose
#include "http/bio_io.h"

// src: PES6 src/overlays/https/func_00BA9720.c func_00BA9720
int scefd_free(BIO *bio) {
    if (!bio) {
        return 0;
    }
    if (bio->shutdown) {
        if (bio->init) {
            sceClose(bio->num);
        }
        bio->init = 0;
        bio->flags = 0;
    }
    return 1;
}
