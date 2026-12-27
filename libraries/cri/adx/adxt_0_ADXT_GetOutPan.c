// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetOutPan.c */
/* CRI ADX player: the pan.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

char E02080826_ADXT_GetOutPan_parameter_error[48] = "E02080826 ADXT_GetOutPan: parameter error";

/* The pan of channel ch; 0, after an error report, without a handle. */
// src: DW4 src/cri/adxt.c ADXT_GetOutPan
int ADXT_GetOutPan(AdxtObj *adxt, int ch) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080826_ADXT_GetOutPan_parameter_error);
        return 0;
    }
    return adxt->outpan[ch];
}
