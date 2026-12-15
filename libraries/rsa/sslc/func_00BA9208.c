// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA9208.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BIO_new_file: a file BIO opened on a named file, or null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9208.c. */

#include "http/types_5.h"

typedef struct Bio Bio;

typedef struct BioMethod BioMethod;

extern BioMethod *BIO_s_file(void);

extern Bio *BIO_new(BioMethod *);

extern int BIO_open_file(Bio *, const char *, const char *), BIO_free(Bio *);

// src: PES6 src/overlays/https/func_00BA9208.c func_00BA9208
Bio *BIO_new_file(const char *name, const char *mode) {
    Bio *bio = BIO_new(BIO_s_file());
    if (bio) {
        if (BIO_open_file(bio, name, mode) > 0) {
            return bio;
        }
        BIO_free(bio);
    }
    return 0;
}
