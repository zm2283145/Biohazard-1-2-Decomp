// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXM_SetCbErr.c */
/* CRI ADX on the PS2: the error function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#include "cri/adx_ps2.h"

/* Registers the function the server manager reports errors to. */
// src: DW4 src/cri/adxps2.c ADXM_SetCbErr
void ADXM_SetCbErr(SvmErrFunc func, void *obj) {
    SVM_SetCbErr(func, obj);
}
