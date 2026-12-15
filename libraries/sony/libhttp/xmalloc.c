// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libhttp > xmalloc.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): xmalloc, through the hook the user set, or the C library's malloc.
   From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libinsck/libinsck_357D40.c. */

extern void *(*sceHTTPLibMallocFunction)(unsigned int);
void *malloc(unsigned int);

// src: SYPHON src/lib/libinsck/libinsck_357D40.c my_malloc
void *xmalloc(unsigned int size) {
    if (sceHTTPLibMallocFunction != 0) {
        return sceHTTPLibMallocFunction(size);
    }
    return malloc(size);
}
