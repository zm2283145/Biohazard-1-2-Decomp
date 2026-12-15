// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > intr_7_f2.c */
/* Sony's kernel library (libkernl): switching a DMA channel interrupt on from an interrupt handler. */
#include "sdk/libkernl/eekernel_4.h"
#define SYNC() __asm__ __volatile__("sync" : : : "memory")

/* Switches the interrupt of a DMA channel on and waits for the write to finish. */
// src: ICO sce/libkernl/intr.c iDisableDmac
int iEnableDmac(int channel) {
    int r = _iEnableDmac(channel);
    SYNC();
    return r;
}
