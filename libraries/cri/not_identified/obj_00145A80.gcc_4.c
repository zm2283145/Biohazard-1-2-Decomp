// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00145A80.gcc_4.c */
/* CRI's memory copies: MEM_Copy32.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c. */
#define func_00145E38 MEM_Copy32
#include "cri/mcp.h"

void *func_00145DA8__as_memcpy(void *dst, const void *src, int n) __asm__("memcpy");

/* Copies n bytes: the PS2 version is a plain memcpy. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38
void func_00145E38(void *dst, void *src, int n) {
    func_00145DA8__as_memcpy(dst, src, n);
}
