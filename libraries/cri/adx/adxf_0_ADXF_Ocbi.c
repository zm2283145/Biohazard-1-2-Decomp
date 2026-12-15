// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_Ocbi.c */
/* CRI ADXF: the data cache.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#include "cri/cri_adxf.h"
#include "sdk/libkernl.h"

/* Throws away the cache's copy of a buffer, so that it is read from memory again. */
// src: DW4 src/cri/adxf.c ADXF_Ocbi
void ADXF_Ocbi(void *base, int length) {
    InvalidDCache(base, (char *)base + length - 1);
}
