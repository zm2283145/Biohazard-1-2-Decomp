// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetIbufRemainTime.c */
/* CRI ADX player: how long the input lasts.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

char E02080835_ADXT_GetIbufRemainTime_parameter_error[56] = "E02080835 ADXT_GetIbufRemainTime: paramet"
    "er error";

/* How many seconds of sound the input buffer holds. -1, after an error report, without a handle. */
// src: DW4 src/cri/adxt.c ADXT_GetIbufRemainTime
float ADXT_GetIbufRemainTime(AdxtObj *adxt) {
    float time;
    int nbyte;
    int nch;

    time = 0.0f;
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080835_ADXT_GetIbufRemainTime_parameter_error);
        return -1.0f;
    }
    if (ADXT_GetStat(adxt) >= ADXT_STAT_PREP && adxt->sji != 0) {
        nbyte = adxt->sji->vtbl->getNumData(adxt->sji, SJ_LIN_DATA);
        nch = ADXT_GetNumChan(adxt);
        time = (float)(nbyte / (nch * 18) * 32) / (float)ADXT_GetSfreq(adxt);
    }
    return time;
}
