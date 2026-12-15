// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetDefOutVol.c */
/* CRI ADX player: the default volume.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"

/* The volume the header asks for; 0 without one. */
// src: DW4 src/cri/adxt.c ADXT_GetDefOutVol
short ADXT_GetDefOutVol(AdxtObj *adxt) {
    return ADXSJD_GetDefOutVol(adxt->sjd);
}
