// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXM_GotoUsrIdleBdr.c */
/* CRI ADX on the PS2: waiting for the user idle thread.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#include "cri/adx_ps2.h"

/* Waits until the user idle thread (server type 7) is at the end of a server step. */
// src: DW4 src/cri/adxps2.c ADXM_GotoUsrIdleBdr
void ADXM_GotoUsrIdleBdr(void) {
    SVM_GotoSvrBorder(7);
}
