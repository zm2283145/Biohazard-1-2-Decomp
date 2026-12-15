// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > intr_6_f2.c */
/* Sony's kernel library (libkernl): switching a DMA channel interrupt off from an interrupt handler. */
#include "sdk/libkernl/eekernel_4.h"
#define SYNC() __asm__ __volatile__("sync" : : : "memory")

/* Switches the interrupt of a DMA channel off and waits for the write to finish. */
// src: ICO sce/libkernl/intr.c iDisableDmac
int iDisableDmac(int channel) {
    int r = _iDisableDmac(channel);
    SYNC();
    return r;
}
