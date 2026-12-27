// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxtsml.c */
/* CRI ADX player: seamless playing of a list of files.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxtsml.c. */
#include "cri/cri_adxt.h"
#include "cri/adxcrs.h"
#include "cri/adxerrs.h"

char D_0021C018[48] = "E02080850 ADXT_StartSeamless: parameter error";

/* Plays the files in the player's list one after the other without a gap. */
// src: DW4 src/cri/adxtsml.c ADXT_StartSeamless
void ADXT_StartSeamless(AdxtObj *adxt) {
    LscObj *lsc = adxt->lsc; /* @bug: read before the test for a missing handle */
    SfdSj *sji;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(D_0021C018 /* "E02080850 ADXT_StartSeamless: parameter error" */);
        return;
    }
    ADXT_StopWithoutLsc(adxt);
    ADXCRS_Lock();
    adxt_start_sj(adxt, adxt->sjf);
    sji = adxt->sji;
    sji->vtbl->reset(sji);
    adxt->pmode = ADXT_PMODE_SLFILE;
    LSC_SetFlowLimit(lsc, adxt->minsct << 11);
    ADXCRS_Unlock();
    LSC_Start(lsc);
    adxt->lnkflg = 1;
}
