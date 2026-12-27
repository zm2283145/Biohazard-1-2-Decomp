// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetNumChan.c */
/* CRI ADX player: the channels.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

char E02080820_ADXT_GetNumChan_parameter_error[48] = "E02080820 ADXT_GetNumChan: parameter error";

/* How many channels the sound has; 0 before its header has been read. -1, after an error report, without a handle. */
// src: DW4 src/cri/adxt.c ADXT_GetNumChan
int ADXT_GetNumChan(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080820_ADXT_GetNumChan_parameter_error);
        return -1;
    }
    if (adxt->stat >= ADXT_STAT_PREP) {
        return ADXSJD_GetNumChan(adxt->sjd);
    }
    return 0;
}
