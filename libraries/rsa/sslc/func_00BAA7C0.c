// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAA7C0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BUF_strdup: a heap copy of a string; null gives null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA7C0.c. */

#include "http/m2c.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
u32 strlen_call(s8 *) __asm__("strlen");

void *memcpy_call(void *, void *, u32) __asm__("memcpy");

extern void *memcpy_call(void *, void *, u32);

extern u32 strlen_call(s8 *);

extern void ERR_put_error(s32, s32, s32, s32, s32);

void *R_malloc(u32);

// src: PES6 src/overlays/https/func_00BAA7C0.c func_00BAA7C0
s32 BUF_strdup(s32 string) {
    u32 size;
    void *copy;

    if (string == 0) {
        return 0;
    }
    size = strlen_call((s8 *)string) + 1;
    copy = R_malloc(size);
    if (copy == NULL) {
        ERR_put_error(7, 0x66, 0x21, 0, 0);
        return 0;
    }
    memcpy_call(copy, (void *)string, size);
    return (s32)copy;
}
