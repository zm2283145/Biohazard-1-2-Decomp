// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_StopPtLd.c */
/* CRI ADXF: stopping the loading of an archive list.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#include "cri/cri_adxf.h"

extern AdxfHandle *adxf_ldptnw_hn;
extern int adxf_ldptnw_ptid;

void adxf_CloseLdptnwHn(void);

/* Stops the loading of an archive's file list, when one is being loaded. */
// src: DW4 src/cri/adxf.c ADXF_StopPtLd
void ADXF_StopPtLd(void) {
    if (adxf_ldptnw_hn != 0 && adxf_ldptnw_ptid >= 0) {
        if (ADXF_GetStat(adxf_ldptnw_hn) != 1) {
            ADXF_Stop(adxf_ldptnw_hn);
        }
        adxf_CloseLdptnwHn();
    }
}
