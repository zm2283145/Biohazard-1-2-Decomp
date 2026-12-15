// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libhttp > obj_001487F0.gcc.c */
/* NETHTTP.BIN: libhttp's memory: the last caller of its allocator, and freeing a block.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001487F0.gcc.c. */

extern void *last_mfunc_ra;

void xfree();

// src: DMC3 src/lib/cri/adx/obj_001487F0.gcc.c func_00148808
void *sceHTTPLibGetMemoryFunctionRA(void) {
    return last_mfunc_ra;
}

// src: DMC3 src/lib/cri/adx/obj_001487F0.gcc.c func_00148940
void sceHTTPFreeMemory() {
    xfree(); /* match: the argument passes through */
}
