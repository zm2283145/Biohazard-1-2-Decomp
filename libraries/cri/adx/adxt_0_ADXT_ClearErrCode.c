// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_ClearErrCode.c */
/* CRI ADX player: clearing the error.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

char E02080844_ADXT_ClearErrCode_parameter_error[48] = "E02080844 ADXT_ClearErrCode: parameter error";

/* Clears the error code and the counts behind it. */
// src: DW4 src/cri/adxt.c ADXT_ClearErrCode
void ADXT_ClearErrCode(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080844_ADXT_ClearErrCode_parameter_error);
        return;
    }
    adxt->ercode = ADXT_ERR_OK;
    adxt->edecpos = 0;
    adxt->edeccnt = 0;
    adxt->eshrtcnt = 0;
}
