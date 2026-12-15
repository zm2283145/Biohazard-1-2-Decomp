// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_adxt_start_sj.c */
/* CRI ADX player: starting on an input stream.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"

extern int adxt_vsync_cnt;

/* Starts decoding from sji: empties the outputs and clears the play counts. */
// src: DW4 src/cri/adxt.c adxt_start_sj
void adxt_start_sj(AdxtObj *adxt, SfdSj *sji) {
    int i;

    for (i = 0; i < adxt->maxnch; i++) {
        adxt->sjo[i]->vtbl->reset(adxt->sjo[i]);
    }
    ADXSJD_SetInSj(adxt->sjd, sji);
    adxt->sji = sji;
    ADXSJD_Start(adxt->sjd);
    adxt->stat = ADXT_STAT_DECINFO;
    adxt->lesct = 0x7fffffff;
    adxt->trpnsmpl = -1;
    adxt->lpcnt = 0;
    adxt->pstready_flag = 0;
    adxt->vtime = 0;
    adxt->decofst = 0;
    adxt->vbase = adxt_vsync_cnt;
    if (adxt->amp != 0) {
        ADXAMP_Start(adxt->amp);
    }
}
