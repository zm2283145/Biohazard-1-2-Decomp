// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetInputSj.c */
/* CRI ADX player: the input stream.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

char E02080833_ADXT_GetInputSj_parameter_error[48] = "E02080833 ADXT_GetInputSj: parameter error";

/* The joint the decoder reads; 0 without one or, after an error report, without a handle. */
// src: DW4 src/cri/adxt.c ADXT_GetInputSj
SfdSj *ADXT_GetInputSj(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080833_ADXT_GetInputSj_parameter_error);
        return 0;
    }
    return adxt->sji;
}
