// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXPS2_WaitVsync.c */
/* CRI ADX on the PS2: waiting for the vertical sync.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#define ADXM_ExecVsyncFrame ADXM_WaitVsync
#include "cri/adx_ps2.h"

/* Waits for the next vertical sync. */
// src: DW4 src/cri/adxps2.c ADXPS2_WaitVsync
void ADXPS2_WaitVsync(void) {
    ADXM_ExecVsyncFrame();
}
