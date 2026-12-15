// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libhttp > func_00C0C3E8.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp).
   sceHTTPLibTerminateMemory: shuts the library's own allocator down when it is the one in use. */

#include "http/types_5.h"

typedef void *Allocator(u32 size);

extern Allocator *sceHTTPLibMallocFunction;

extern Allocator lmalloc;

extern u64 lmalloc_terminate(void);

// src: PES6 src/overlays/https/func_00C0C3E8.c func_00C0C3E8
u64 sceHTTPLibTerminateMemory(void) {
    if (sceHTTPLibMallocFunction == lmalloc) {
        return lmalloc_terminate();
    }
    return 0;
}
