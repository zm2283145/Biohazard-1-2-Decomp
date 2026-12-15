// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > intr_f2.c */
/* Sony's kernel library (libkernl): switching an interrupt on or off from an interrupt handler.
   From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/intr.c. */
#include "sdk/libkernl/eekernel_4.h"
#define SYNC() __asm__ __volatile__("sync" : : : "memory")

/* Switches an interrupt on and waits for the write to finish. */
// src: ICO sce/libkernl/intr.c iEnableIntc
int iEnableIntc(int cause) {
    int r = _iEnableIntc(cause);
    SYNC();
    return r;
}

/* Switches an interrupt off and waits for the write to finish. */
// src: ICO sce/libkernl/intr.c iDisableIntc
int iDisableIntc(int cause) {
    int r = _iDisableIntc(cause);
    SYNC();
    return r;
}
