// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BC0988.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_get_mem_functions: reads back the malloc, realloc and free functions; each output may be null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC0988.c. */

#include "http/m2c.h"

extern s32 D_0071868C;

extern s32 D_00718690;

extern s32 D_00718694;

// src: PES6 src/overlays/https/func_00BC0988.c func_00BC0988
void R_get_mem_functions(s32 *mallocOut, s32 *reallocOut, s32 *freeOut) {
    if (mallocOut != NULL) {
        *mallocOut = D_0071868C;
    }
    if (reallocOut != NULL) {
        *reallocOut = D_00718690;
    }
    if (freeOut != NULL) {
        *freeOut = D_00718694;
    }
}
