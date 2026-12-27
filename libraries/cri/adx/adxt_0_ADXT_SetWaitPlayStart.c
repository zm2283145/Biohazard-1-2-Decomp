// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_SetWaitPlayStart.c */
/* CRI ADX player: making it wait before it plays.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

char E02080830_ADXT_SetWaitPlayStart_parameter_error[56] = "E02080830 ADXT_SetWaitPlayStart: parameter"
    " error";

/* Switches on or off that the player waits, once ready, until it is told to start. */
// src: DW4 src/cri/adxt.c ADXT_SetWaitPlayStart
void ADXT_SetWaitPlayStart(AdxtObj *adxt, int flg) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080830_ADXT_SetWaitPlayStart_parameter_error);
        return;
    }
    adxt->pstwait_flag = flg;
}
