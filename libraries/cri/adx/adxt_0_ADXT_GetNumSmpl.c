// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetNumSmpl.c */
/* CRI ADX player: the length of the sound.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

char E02080817_ADXT_GetNumSmpl_parameter_error[48] = "E02080817 ADXT_GetNumSmpl: parameter error";

/* The length of the sound in samples; 0 before its header has been read. -1, after an error report, without a
   handle. */
// src: DW4 src/cri/adxt.c ADXT_GetNumSmpl
int ADXT_GetNumSmpl(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080817_ADXT_GetNumSmpl_parameter_error);
        return -1;
    }
    if (adxt->stat >= ADXT_STAT_PREP) {
        return ADXSJD_GetTotalNumSmpl(adxt->sjd);
    }
    return 0;
}
