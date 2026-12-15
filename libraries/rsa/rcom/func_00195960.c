// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > rsa > rcom > func_00195960.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_lock_set_cb: installs the application's locking callback.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libpad/func_00195960.c. */

#include "http/m2c.h"

extern char D_00718600[];

// src: PES6 src/overlays/ntgui2eu/sdk/libpad/func_00195960.c func_00195960
s32 R_lock_set_cb(s32 callback) {
    (*(s32 *)D_00718600) = callback;
    return 1;
}
