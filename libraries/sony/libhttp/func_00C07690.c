// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libhttp > func_00C07690.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp).
   sceHTTPCloneURI: a deep copy of a parsed address; null when any string cannot be copied.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C07690.c. */

/* the shared headers below still use these donor placeholders */
#define func_00C07798 sceHTTPFreeURI
#include "http/client_state.h"

extern void *xcalloc(u32 count, u32 size);

extern char *sceHTTPLibStrsave(const char *s);

// src: PES6 src/overlays/https/func_00C07690.c func_00C07690
HttpAddress *sceHTTPCloneURI(const HttpAddress *src) {
    HttpAddress *dst;
    if (!src) {
        return 0;
    }
    dst = xcalloc(1, sizeof(*dst));
    if (!dst) {
        return 0;
    }
    dst->component[0] = sceHTTPLibStrsave(src->component[0]);
    if (!dst->component[0] && src->component[0]) {
        goto failed;
    }
    dst->component[1] = sceHTTPLibStrsave(src->component[1]);
    if (!dst->component[1] && src->component[1]) {
        goto failed;
    }
    dst->component[2] = sceHTTPLibStrsave(src->component[2]);
    if (!dst->component[2] && src->component[2]) {
        goto failed;
    }
    dst->component[3] = sceHTTPLibStrsave(src->component[3]);
    if (!dst->component[3] && src->component[3]) {
        goto failed;
    }
    dst->number = src->number;
    dst->suffix[0] = sceHTTPLibStrsave(src->suffix[0]);
    if (!dst->suffix[0] && src->suffix[0]) {
        goto failed;
    }
    dst->suffix[1] = sceHTTPLibStrsave(src->suffix[1]);
    if (!dst->suffix[1] && src->suffix[1]) {
        goto failed;
    }
    return dst;
failed:
    sceHTTPFreeURI(dst);
    return 0;
}
