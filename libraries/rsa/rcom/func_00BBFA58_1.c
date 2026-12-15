// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BBFA58_1.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: R_EITEMS_new.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBFA58.c. */

#include "http/m2c.h"

/* R_EITEM, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ s32 flags; /* 1: allocated */
} REitem;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
s32 memset_call(s32 *, s32, s32) __asm__("memset");

extern s32 memset_call(s32 *, s32, s32);

s32 *R_malloc(M2C_UNK);

// src: PES6 src/overlays/https/func_00BBFA58.c func_00BBFA58
s32 *R_EITEMS_new(void) {
    s32 *items;

    items = R_malloc(0x18);
    if (items == NULL) {
        return NULL;
    }
    memset_call(items, 0, 0x18);
    ((REitem *)items)->flags = 1;
    return items;
}
