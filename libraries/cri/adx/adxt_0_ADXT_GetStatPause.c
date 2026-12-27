// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetStatPause.c */
/* CRI ADX player: whether it is paused.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

char E02080847_ADXT_GetStatPause_parameter_error[48] = "E02080847 ADXT_GetStatPause: parameter error";

/* Whether the player is paused; 0, after an error report, without a handle. */
// src: DW4 src/cri/adxt.c ADXT_GetStatPause
int ADXT_GetStatPause(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080847_ADXT_GetStatPause_parameter_error);
        return 0;
    }
    return adxt->pause_flag;
}
