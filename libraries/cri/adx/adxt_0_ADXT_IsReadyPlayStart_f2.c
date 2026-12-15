// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxt_0_ADXT_IsReadyPlayStart_f2.c */
/* CRI ADX player: ready to start.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#define E02080831_ADXT_IsReadyPlayStart_parameter_error D_00223D08
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern char E02080831_ADXT_IsReadyPlayStart_parameter_error[];

/* Whether a player told to wait is ready to start. -1, after an error report, without a handle. */
// src: DW4 src/cri/adxt.c ADXT_IsReadyPlayStart
int ADXT_IsReadyPlayStart(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080831_ADXT_IsReadyPlayStart_parameter_error);
        return -1;
    }
    return adxt->pstready_flag;
}
