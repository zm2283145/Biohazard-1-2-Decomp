// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BCC5D0.c */
/* netdnas: installs a copy of the temporary Diffie-Hellman parameters, with a new key, in the given slot. */

#include "ssl/netdnas_sslc.h"

extern SslcDh *func_006E2280(SslcDh *dh); /* DH_params_dup */
extern s32 func_006E2160(SslcDh *dh);     /* DH_generate_key */

/* likely: set_dh (high; same instructions as nethttp's set_dh; name held: already a symbol of the game) */
// src: PES6 src/overlays/https/func_00BCC5D0.c func_00BCC5D0
s32 func_006FC588(SslcDh **slot, SslcDh *key) {
    SslcDh *copy = func_006E2280(key);

    if (!copy || !func_006E2160(copy)) {
        func_006E3848(20, 214, 0x805, 0, 0);
        return 0;
    }
    if (*slot) {
        func_006E1EF0(*slot);
    }
    *slot = copy;
    return 1;
}
