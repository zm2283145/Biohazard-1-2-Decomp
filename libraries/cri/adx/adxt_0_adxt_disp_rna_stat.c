// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_adxt_disp_rna_stat.c */
/* CRI ADX player: printing how full the output buffers are.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "sdk/libkernl.h"

char ntmp0_4d_ntmp2_4d_sum_4d[32] = "ntmp0=%4d, ntmp2=%4d, sum=%4d\n";

char niop0_4d_niop2_4d_sum_4d[32] = "niop0=%4d, niop2=%4d, sum=%4d\n";

char stat_4d_ttl_4d[24] = "stat=%4d, ttl=%4d\n";

/* Prints how many bytes of channel 0 wait and how many have room, on the EE side and on the IOP side. */
// src: DW4 src/cri/adxt.c adxt_disp_rna_stat
void adxt_disp_rna_stat(AdxtObj *adxt) {
    Ps2Rna *rna = adxt->rna;
    void *sjrmt = PS2RNA_GetSjRmt(rna, 0);
    SfdSj *sjuni = PS2RNA_GetSjUni(rna, 0);
    int ntmp1 = sjuni->vtbl->getNumData(sjuni, SJ_LIN_DATA);
    int ntmp0 = sjuni->vtbl->getNumData(sjuni, SJ_LIN_FREE);
    int niop1 = SJRMT_GetNumData(sjrmt, SJ_LIN_DATA);
    int niop0 = SJRMT_GetNumData(sjrmt, SJ_LIN_FREE);

    scePrintf(ntmp0_4d_ntmp2_4d_sum_4d, ntmp1, ntmp0, ntmp1 + ntmp0);
    scePrintf(niop0_4d_niop2_4d_sum_4d, niop1, niop0, niop1 + niop0);
    scePrintf(stat_4d_ttl_4d, adxt->stat, ntmp1 + ntmp0 + niop1 + niop0);
}
