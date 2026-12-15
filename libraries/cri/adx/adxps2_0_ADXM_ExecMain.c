// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXM_ExecMain.c */
/* CRI ADX on the PS2: the main server.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#include "cri/adx_ps2.h"

/* Runs the server manager's main servers once. */
// src: DW4 src/cri/adxps2.c ADXM_ExecMain
void ADXM_ExecMain(void) {
    SVM_ExecSvrMain();
}
