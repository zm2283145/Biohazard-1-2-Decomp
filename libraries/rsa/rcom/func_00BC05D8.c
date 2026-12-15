// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BC05D8.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_lock_num: the number of lock identifiers in use, built-in and application.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC05D8.c. */

#include "http/m2c.h"

M2C_UNK R_lock_ctrl(M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

extern s32 *app_locks;

extern char D_0071D598[];

// src: PES6 src/overlays/https/func_00BC05D8.c func_00BC05D8
s32 R_lock_num(void) {
    s32 count;

    R_lock_ctrl(9, 0x18, ((void *)D_0071D598), 0xC4);
    count = 0x1B;
    if (app_locks != NULL) {
        count = *app_locks + 0x1B;
    }
    R_lock_ctrl(0xA, 0x18, ((void *)D_0071D598), 0xCA);
    return count;
}
