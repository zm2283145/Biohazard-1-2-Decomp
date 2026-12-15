// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetDefPan.c */
/* CRI ADX player: the default pan.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"

/* The pan the header asks for; -128 without one. */
// src: DW4 src/cri/adxt.c ADXT_GetDefPan
short ADXT_GetDefPan(AdxtObj *adxt, int ch) {
    return ADXSJD_GetDefPan(adxt->sjd, ch);
}
