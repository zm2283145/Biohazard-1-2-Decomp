// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_StopWithoutLsc.c */
/* CRI ADX player: stopping the output and the decoder.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#define PS2RNA_SetStopFlag PS2RNA_SetDiscardSw
#include "cri/adxrna.h"
#include "cri/adxcrs.h"

/* Stops the output and the decoder, and leaves a seamless file list to the caller. */
// src: DW4 src/cri/adxt.c ADXT_StopWithoutLsc
void ADXT_StopWithoutLsc(AdxtObj *adxt) {
    SfdSj *sji;

    ADXCRS_Lock();
    ADXRNA_SetTransSw(adxt->rna, 0);
    ADXRNA_SetPlaySw(adxt->rna, 0);
    PS2RNA_SetStopFlag(adxt->rna, 1);
    ADXSJD_Stop(adxt->sjd);
    if (adxt->pmode == ADXT_PMODE_MEM) {
        sji = adxt->sji;
        if (sji != 0) {
            adxt->sji = 0;
            sji->vtbl->destroy(sji);
        }
    }
    if (adxt->amp != 0) {
        ADXAMP_Stop(adxt->amp);
    }
    adxt->sji = 0;
    adxt->stat = ADXT_STAT_STOP;
    adxt->stm_req = 0;
    ADXCRS_Unlock();
}
