// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_IsIbufSafety.c */
/* CRI ADX player: whether the input buffer is full enough.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

char E02080836_ADXT_IsIbufSafety_parameter_error[48] = "E02080836 ADXT_IsIbufSafety: parameter error";

/* Whether the input buffer holds so much that the player need not read more yet. -1, after an error report, without
   a handle. */
// src: DW4 src/cri/adxt.c ADXT_IsIbufSafety
int ADXT_IsIbufSafety(AdxtObj *adxt) {
    SfdSj *sji;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080836_ADXT_IsIbufSafety_parameter_error);
        return -1;
    }
    sji = adxt->sji;
    if (sji != 0) {
        if (sji->vtbl->getNumData(sji, SJ_LIN_DATA) < adxt->minsct << 11) {
            return 0;
        }
        return 1;
    }
    return 0;
}
