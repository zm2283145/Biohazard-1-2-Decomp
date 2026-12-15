// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libhttp > xrealloc.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): xrealloc, through the hook the user set, or the C library's realloc.
   From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libinsck/libinsck_357D40.c. */

extern void *(*sceHTTPLibReallocFunction)(void *, unsigned int);
void *realloc(void *, unsigned int);

// src: SYPHON src/lib/libinsck/libinsck_357D40.c my_malloc
void *xrealloc(void *p, unsigned int size) {
    if (sceHTTPLibReallocFunction != 0) {
        return sceHTTPLibReallocFunction(p, size);
    }
    return realloc(p, size);
}
