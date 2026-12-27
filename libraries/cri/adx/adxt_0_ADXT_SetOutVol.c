// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_SetOutVol.c */
/* CRI ADX player: the volume.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/adxrna.h"

char E02080823_ADXT_SetOutVol_parameter_error[48] = "E02080823 ADXT_SetOutVol: parameter error";

/* Sets the volume, which is added to the one the header asks for. */
// src: DW4 src/cri/adxt.c ADXT_SetOutVol
void ADXT_SetOutVol(AdxtObj *adxt, int vol) {
    Ps2Rna *rna;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080823_ADXT_SetOutVol_parameter_error);
        return;
    }
    adxt->outvol = vol;
    rna = adxt->rna;
    ADXRNA_SetOutVol(rna, adxt->outvol + ADXSJD_GetDefOutVol(adxt->sjd));
}
