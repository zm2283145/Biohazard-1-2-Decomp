// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXPS2_Unlock.c */
/* CRI ADX on the PS2: leaving the critical section.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#include "cri/adx_ps2.h"

/* Leaves the critical section. */
// src: DW4 src/cri/adxps2.c ADXPS2_Unlock
void ADXPS2_Unlock(void) {
    SVM_Unlock();
}
