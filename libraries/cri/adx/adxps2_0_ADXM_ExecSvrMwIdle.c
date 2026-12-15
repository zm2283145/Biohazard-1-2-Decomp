// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXM_ExecSvrMwIdle.c */
/* CRI ADX on the PS2: the middleware idle server.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#include "cri/svm.h"

/* Runs the server manager's middleware idle servers once. */
// src: DW4 src/cri/adxps2.c ADXM_ExecSvrMwIdle
void ADXM_ExecSvrMwIdle(void) {
    SVM_ExecSvrMwIdle();
}
