// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB29D0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: rc4_init_key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB29D0.c. */

#include "http/m2c.h"

/* a cipher context, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x78];
    /* 0x78 */ void *cipher_data;
} EvpCipherCtx;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
void *memcpy_call(void *, void *, u32) __asm__("memcpy");

extern void *memcpy_call(void *, void *, u32);

extern s32 EVP_CIPHER_CTX_key_length(void *);

extern void RC4_set_key(void *, s32, s32);

// src: PES6 src/overlays/https/func_00BB29D0.c func_00BB29D0
void rc4_init_key(s32 ctx, s32 key) {
    void *cipherData;

    cipherData = ((EvpCipherCtx *)ctx)->cipher_data;
    if (key != 0) {
        memcpy_call(cipherData, (void *)key, EVP_CIPHER_CTX_key_length((void *)ctx));
    }
    RC4_set_key(cipherData + 0x10, EVP_CIPHER_CTX_key_length((void *)ctx), (s32)cipherData);
}
