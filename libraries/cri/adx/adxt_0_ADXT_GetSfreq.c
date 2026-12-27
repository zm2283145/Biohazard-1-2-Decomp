// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetSfreq.c */
/* CRI ADX player: the sample rate.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

char E02080819_ADXT_GetSfreq_parameter_error[48] = "E02080819 ADXT_GetSfreq: parameter error";

/* The sample rate; 0 before the header has been read. -1, after an error report, without a handle. */
// src: DW4 src/cri/adxt.c ADXT_GetSfreq
int ADXT_GetSfreq(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080819_ADXT_GetSfreq_parameter_error);
        return -1;
    }
    if (adxt->stat >= ADXT_STAT_PREP) {
        return ADXSJD_GetSfreq(adxt->sjd);
    }
    return 0;
}
