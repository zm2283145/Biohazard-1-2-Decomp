// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXM_ExecSvrAll.c */
/* CRI ADX on the PS2: every server at once.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#include "cri/adx_ps2.h"

/* Runs the user vertical sync, vertical sync, main and both idle servers once; the file system servers are not among
   them. */
// src: DW4 src/cri/adxps2.c ADXM_ExecSvrAll
int ADXM_ExecSvrAll(void) {
    SVM_ExecSvrUsrVsync();
    SVM_ExecSvrVsync();
    SVM_ExecSvrMain();
    SVM_ExecSvrMwIdle();
    SVM_ExecSvrUsrIdle();
    return 0;
}
