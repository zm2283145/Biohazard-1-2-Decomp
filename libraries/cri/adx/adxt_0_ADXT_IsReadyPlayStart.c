// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_IsReadyPlayStart.c */
/* CRI ADX player: whether a waiting player is ready.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

char E02080831_ADXT_IsReadyPlayStart_parameter_error[56] = "E02080831 ADXT_IsReadyPlayStart: parameter"
    " error";

/* Whether a player told to wait is ready to start. -1, after an error report, without a handle. */
// src: DW4 src/cri/adxt.c ADXT_IsReadyPlayStart
int ADXT_IsReadyPlayStart(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080831_ADXT_IsReadyPlayStart_parameter_error);
        return -1;
    }
    return adxt->pstready_flag;
}
