// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libhttp > func_00C07A08.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp).
   sceHTTPIsAbsoluteURI: true when the address matches the absolute-address prefix.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C07A08.c. */

#include "http/types_5.h"

extern s32 sceHTTPLibStrcasesub(s32, s32);

extern char D_0071A338[];

// src: PES6 src/overlays/https/func_00C07A08.c func_00C07A08
s32 sceHTTPIsAbsoluteURI(s32 uri) {
    if (uri == 0) {
        return 0;
    }
    return sceHTTPLibStrcasesub(uri, (s32)((void *)D_0071A338)) == 0;
}
