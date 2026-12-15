// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > libkernl_4.c */
/* main: Sony and C runtime library code (libkernl). */

#include "libgcc/types_7.h"

int Deci2Call(int cmd, void* arg);
#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (void *)(a1)))

#undef Deci2Call

#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (void *)(a1)))

#undef Deci2Call

#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (a1)))

#undef Deci2Call

#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (void *)(a1)))

#undef Deci2Call

extern int Deci2Call(int cmd, void* arg);

#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (void *)(a1)))

#undef Deci2Call

#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (void *)(a1)))

#undef Deci2Call

#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (void *)(a1)))

#undef Deci2Call

#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (a1)))

// src: SYPHON src/lib/libkernl/libkernl_4.c sceDeci2ExLock
void sceDeci2ExLock(int a) { int r[4]; r[0] = a; Deci2Call(-8, r); }
#undef Deci2Call

#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (void *)(a1)))

/* SDK: issues command -9 with a single parameter. */
// src: SYPHON src/lib/libkernl/libkernl_4.c sceDeci2ExUnLock
void sceDeci2ExUnLock(int a) {
    int params[1];
    params[0] = a;
    Deci2Call(-9, params);
}
#undef Deci2Call

#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (a1)))

#undef Deci2Call
