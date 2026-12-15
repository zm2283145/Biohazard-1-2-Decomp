// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libhttp > func_00C07798.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp).
   sceHTTPFreeURI: frees a parsed address and its strings.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C07798.c. */

/* the shared headers below still use these donor placeholders */
#define func_00C07798 sceHTTPFreeURI
#define func_00C0B7D0 xfree
#include "http/client_state.h"

// src: PES6 src/overlays/https/func_00C07798.c func_00C07798
s32 sceHTTPFreeURI(HttpAddress *address) {
    if (!address) {
        return 0;
    }
    if (address->component[0]) {
        xfree(address->component[0]);
    }
    if (address->component[1]) {
        xfree(address->component[1]);
    }
    if (address->component[2]) {
        xfree(address->component[2]);
    }
    if (address->component[3]) {
        xfree(address->component[3]);
    }
    if (address->suffix[0]) {
        xfree(address->suffix[0]);
    }
    if (address->suffix[1]) {
        xfree(address->suffix[1]);
    }
    xfree(address);
    return 0;
}
