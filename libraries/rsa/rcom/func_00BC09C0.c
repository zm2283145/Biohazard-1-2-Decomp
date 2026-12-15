// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BC09C0.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_get_locked_mem_functions: reads back the locked malloc and free functions; each output may be null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC09C0.c. */

#include "http/m2c.h"

extern s32 D_00718684;

extern s32 D_00718688;

// src: PES6 src/overlays/https/func_00BC09C0.c func_00BC09C0
void R_get_locked_mem_functions(s32 *mallocOut, s32 *freeOut) {
    if (mallocOut != NULL) {
        *mallocOut = D_00718684;
    }
    if (freeOut != NULL) {
        *freeOut = D_00718688;
    }
}
