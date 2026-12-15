// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libhttp > func_00C04570.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp).
   search: the first header in a list with this name, ignoring case.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C04570.c. */

#include "http/types_5.h"
#include "http/client_state.h"

extern s32 sceHTTPLibStrcasecmp(const char *left, const char *right);

// src: PES6 src/overlays/https/func_00C04570.c func_00C04570
HttpHeader *search(HttpHeader *header, const char *name) {
    while (header && sceHTTPLibStrcasecmp(header->name, name) != 0) {
        header = header->next;
    }
    return header;
}
