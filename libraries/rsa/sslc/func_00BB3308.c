// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB3308.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ERR_free_strings.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3308.c. */

#include "http/m2c.h"
#include "nethttp/sslc/common_global.h"

M2C_UNK lh_free(s32);

M2C_UNK R_lock_ctrl(M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

extern char D_0071C188[];

// src: PES6 src/overlays/https/func_00BB3308.c func_00BB3308
void ERR_free_strings(void) {
    s32 strings;
    struct CommonGlobal *global;

    global = get_common_global();
    R_lock_ctrl(9, 1, ((void *)D_0071C188), 0x13E);
    strings = (s32)global->err_strings;
    if (strings != 0) {
        lh_free(strings);
        global->err_strings = 0;
    }
    R_lock_ctrl(0xA, 1, ((void *)D_0071C188), 0x14D);
}
