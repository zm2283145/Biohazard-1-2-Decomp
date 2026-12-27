// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetNumSmplObuf.c */
/* CRI ADX player: the samples in the output buffer.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

char E02080837_ADXT_GetNumSmplObuf_parameter_error[48] = "E02080837 ADXT_GetNumSmplObuf: parameter error";

/* How many decoded samples of channel ch wait to be played. -1, after an error report, for a bad argument. */
// src: DW4 src/cri/adxt.c ADXT_GetNumSmplObuf
int ADXT_GetNumSmplObuf(AdxtObj *adxt, int ch) {
    SfdSj *sjo;

    if (adxt == 0 || ch < 0) {
        ADXERR_CallErrFunc1(E02080837_ADXT_GetNumSmplObuf_parameter_error);
        return -1;
    }
    sjo = adxt->sjo[ch];
    if (sjo != 0) {
        return sjo->vtbl->getNumData(sjo, SJ_LIN_DATA) / 2;
    }
    return 0;
}
