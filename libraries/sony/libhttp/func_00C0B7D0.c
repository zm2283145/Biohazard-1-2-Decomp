// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libhttp > func_00C0B7D0.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp).
   xfree: frees through the application's free function when one is set.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C0B7D0.c. */

/* the shared headers below still use these donor placeholders */
#define func_00C0B7D0 xfree
#include "http/client_state.h"

extern void (*sceHTTPLibFreeFunction)(void *buffer);

extern void free(void *buffer);

// src: PES6 src/overlays/https/func_00C0B7D0.c func_00C0B7D0
void xfree(void *buffer) {
    if (!sceHTTPLibFreeFunction) {
        free(buffer);
        return;
    }
    sceHTTPLibFreeFunction(buffer);
}
