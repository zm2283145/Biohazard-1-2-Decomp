// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_SleepThread.c */
/* CRI ADX on the PS2: putting a thread to sleep.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#include "sdk/libkernl/eekernel.h"

/* Puts the calling thread to sleep. */
// src: DW4 src/cri/adxps2.c adxm_SleepThread
void adxm_SleepThread(void) {
    SleepThread();
}
