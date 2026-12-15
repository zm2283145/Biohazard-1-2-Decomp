// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCC658.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   set_rsa: replaces a temporary RSA slot with a copy of the key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC658.c. */

#include "http/types_5.h"

extern void *RSA_dup(const void *);

extern void RSA_free(void *), ERR_put_error(s32, s32, s32, const char *, s32);

// src: PES6 src/overlays/https/func_00BCC658.c func_00BCC658
s32 set_rsa(void **slot, const void *key) {
    void *copy = RSA_dup(key);
    if (!copy) {
        ERR_put_error(20, 215, 0x804, 0, 0);
        return 0;
    }
    if (*slot) {
        RSA_free(*slot);
    }
    *slot = copy;
    return 1;
}
