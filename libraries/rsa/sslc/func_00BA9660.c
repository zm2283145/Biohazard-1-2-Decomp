// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA9660.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   file_gets: the file BIO's line read; returns the line's length.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9660.c. */

#include "http/ssleay_091b_types.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
size_t strlen_call(const char *) __asm__("strlen");

extern char *Libc_Fgets(char *, int, FILE *);

extern size_t strlen_call(const char *);

// src: PES6 src/overlays/https/func_00BA9660.c func_00BA9660
int file_gets(BIO *bp, char *buf, int size) {
    int ret = 0;
    buf[0] = '\0';
    Libc_Fgets(buf, size, (FILE *)bp->ptr);
    if (buf[0] != '\0') {
        ret = strlen_call(buf);
    }
    return ret;
}
