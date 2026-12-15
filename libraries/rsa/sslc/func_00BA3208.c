// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA3208.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BIO_copy_next_retry.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA3208.c. */

#include "http/m2c.h"

/* a BIO, as far as this reaches it */
typedef struct bio_retry_st {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ s32 retry_reason;
    /* 0x1C */ char unk_1C[0x8];
    /* 0x24 */ struct bio_retry_st *next_bio;
} BioRetry;

extern void BIO_set_flags(void *, s32);

extern s32 BIO_get_retry_flags(void *);

// src: PES6 src/overlays/https/func_00BA3208.c func_00BA3208
void BIO_copy_next_retry(s32 bio) {
    BIO_set_flags((void *)bio, BIO_get_retry_flags(((BioRetry *)bio)->next_bio));
    ((BioRetry *)bio)->retry_reason = ((BioRetry *)bio)->next_bio->retry_reason;
}
