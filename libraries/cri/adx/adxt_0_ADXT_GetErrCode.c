// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetErrCode.c */
/* CRI ADX player: its error.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

char E02080843_ADXT_GetErrCode_parameter_error[48] = "E02080843 ADXT_GetErrCode: parameter error";

/* The player's error (AdxtErrCode). -1, after an error report, without a handle. */
// src: DW4 src/cri/adxt.c ADXT_GetErrCode
int ADXT_GetErrCode(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080843_ADXT_GetErrCode_parameter_error);
        return -1;
    }
    return adxt->ercode;
}
