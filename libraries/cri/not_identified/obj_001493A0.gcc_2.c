// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001493A0.gcc_2.c */
/* CRI MPS (an empty end) and CRI's memory copy.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001493A0.gcc.c. */
#define func_001493A0 MPSGET_Finish
#define func_001493A8 MEM_Copy
#include "cri/mcp.h"

void *func_0015D820__as_memcpy(void *dst, const void *src, int n) __asm__("memcpy");

/* Nothing to end. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A0
void func_001493A0() {
}

/* Copies n bytes. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A8
void func_001493A8(void *dst, void *src, int n) {
    func_0015D820__as_memcpy(dst, src, n);
}
