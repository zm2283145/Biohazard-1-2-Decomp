// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxt_0_ADXT_SetWaitPlayStart_f2.c */
/* CRI ADX player: waiting before the start.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#define E02080830_ADXT_SetWaitPlayStart_parameter_error D_00223CD0
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern char E02080830_ADXT_SetWaitPlayStart_parameter_error[];

/* Switches on or off that the player waits, once ready, until it is told to start. */
// src: DW4 src/cri/adxt.c ADXT_SetWaitPlayStart
void ADXT_SetWaitPlayStart(AdxtObj *adxt, int flg) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080830_ADXT_SetWaitPlayStart_parameter_error);
        return;
    }
    adxt->pstwait_flag = flg;
}
