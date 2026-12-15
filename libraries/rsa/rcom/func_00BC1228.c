// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BC1228.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_time_new: allocates a time record set to now; null when either step fails.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC1228.c. */

#include "http/m2c.h"

s32 R_time(s32);

s32 R_malloc(M2C_UNK);

M2C_UNK R_free(s32);

// src: PES6 src/overlays/https/func_00BC1228.c func_00BC1228
s32 R_time_new(void) {
    s32 time;
    s32 filled;
    s32 result;

    time = R_malloc(0xC);
    result = 0;
    if (time != 0) {
        filled = R_time(time);
        result = filled;
        if (filled == 0) {
            R_free(time);
            result = filled;
        }
    }
    return result;
}
