// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXPS2_Lock.c */
/* CRI ADX on the PS2: entering the critical section.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#include "cri/adx_ps2.h"

/* Enters the critical section. */
// src: DW4 src/cri/adxps2.c ADXPS2_Lock
void ADXPS2_Lock(void) {
    SVM_Lock();
}
