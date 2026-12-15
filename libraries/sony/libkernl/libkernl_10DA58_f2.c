// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > libkernl_10DA58_f2.c */
/* main: Sony and C runtime library code (libkernl). */
#define iSyncDCache func_00114C58

extern void _sceSDC(int, int);

/* Writes the data cache lines of an address range back to memory, for interrupt handlers. */
// src: SYPHON src/lib/libkernl/libkernl_10DA58.c iSyncDCache
void iSyncDCache(int a0, int a1) {
    _sceSDC(a0 & 0xFFFFFFC0, a1 & 0xFFFFFFC0);
}
