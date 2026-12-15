// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA9810.c */
/* NETHTTP.BIN: library code: scefd_write.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9810.c. */

#include "http/m2c.h"

/* a BIO, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ s32 num; /* the file descriptor */
} ScefdBio;

s32 sceWrite(s32, s32, s32);

extern s32 *__errno(void);

M2C_UNK BIO_set_retry_write(void *);

M2C_UNK BIO_clear_retry_flags(void *);

s32 SIO_fd_should_retry(s32);

// src: PES6 src/overlays/https/func_00BA9810.c func_00BA9810
s32 scefd_write(void *bio, s32 data, s32 length) {
    s32 written;

    *__errno() = 0;
    written = sceWrite(((ScefdBio *)bio)->num, data, length);
    BIO_clear_retry_flags(bio);
    if ((written <= 0) && (SIO_fd_should_retry(written) != 0)) {
        BIO_set_retry_write(bio);
    }
    return written;
}
