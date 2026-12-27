// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetStat.c */
/* CRI ADX player: its state.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

char E02080814_ADXT_GetStat_parameter_error[40] = "E02080814 ADXT_GetStat: parameter error";

/* The player's state (AdxtStat). -1, after an error report, without a handle. */
// src: DW4 src/cri/adxt.c ADXT_GetStat
int ADXT_GetStat(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080814_ADXT_GetStat_parameter_error);
        return -1;
    }
    return adxt->stat;
}
