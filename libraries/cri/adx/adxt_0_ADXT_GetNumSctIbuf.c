// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetNumSctIbuf.c */
/* CRI ADX player: the sectors in the input buffer.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

char E02080834_ADXT_GetNumSctIbuf_parameter_error[48] = "E02080834 ADXT_GetNumSctIbuf: parameter error";

/* How many whole sectors the input buffer holds; 0 without an input. -1, after an error report, without a handle. */
// src: DW4 src/cri/adxt.c ADXT_GetNumSctIbuf
int ADXT_GetNumSctIbuf(AdxtObj *adxt) {
    SfdSj *sji;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080834_ADXT_GetNumSctIbuf_parameter_error);
        return -1;
    }
    sji = adxt->sji;
    if (sji != 0) {
        return sji->vtbl->getNumData(sji, SJ_LIN_DATA) / ADXT_SCT_LEN;
    }
    return 0;
}
