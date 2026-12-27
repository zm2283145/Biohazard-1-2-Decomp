// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_IsCompleted.c */
/* CRI ADX player: whether the sound is over.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

char E02080802_ADXT_IsCompleted_parameter_error[48] = "E02080802 ADXT_IsCompleted: parameter error";

/* Whether the sound has been played to its end. -1, after an error report, without a handle. */
// src: DW4 src/cri/adxt.c ADXT_IsCompleted
int ADXT_IsCompleted(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080802_ADXT_IsCompleted_parameter_error);
        return -1;
    }
    return adxt->stat == ADXT_STAT_PLAYEND;
}
