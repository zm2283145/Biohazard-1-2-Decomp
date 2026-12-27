// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_scan.c */
/* CRI ADX player: when it reads more of the file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

char E02080838_ADXT_SetReloadTime_parameter_error[48] = "E02080838 ADXT_SetReloadTime: parameter error";

char E02080839_ADXT_SetReloadSct_parameter_error[48] = "E02080839 ADXT_SetReloadSct: parameter error";

/* Sets below how much sound the player reads more: time seconds of nch channels at sfreq, at most the whole buffer. */
void ADXT_SetReloadTime(AdxtObj *adxt, float time, int nch, int sfreq) {
    int nsct;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080838_ADXT_SetReloadTime_parameter_error);
        return;
    }
    nsct = (int)(time * sfreq) / 32 * nch * 18 / 2048;
    adxt->minsct = nsct < adxt->maxsct ? nsct : adxt->maxsct;
}

/* Sets below how many sectors the player reads more. */
// src: DW4 src/cri/adxt.c ADXT_SetReloadSct
void ADXT_SetReloadSct(AdxtObj *adxt, int minsct) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080839_ADXT_SetReloadSct_parameter_error);
        return;
    }
    adxt->minsct = minsct;
}
