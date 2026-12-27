// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_Stop.c */
/* CRI ADX player: stopping.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

AdxtHookFunc adxt_stop_func = 0;

char E02080813_ADXT_Stop_parameter_error[40] = "E02080813 ADXT_Stop: parameter error";

/* Stops a player: its decoder, its file and its file list, then its output. */
// src: DW4 src/cri/adxt.c ADXT_Stop
void ADXT_Stop(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080813_ADXT_Stop_parameter_error);
        return;
    }
    if (adxt_stop_func != 0) {
        ADXSJD_Stop(adxt->sjd);
        adxt_stop_func(adxt);
    }
    if (adxt->stm != 0) {
        ADXSTM_ReleaseFileNw(adxt->stm);
    }
    if (adxt->pmode == ADXT_PMODE_SLFILE) {
        LSC_Stop(adxt->lsc);
        if (adxt->sji != 0) {
            adxt->sji->vtbl->reset(adxt->sji);
        }
    }
    ADXT_StopWithoutLsc(adxt);
}
