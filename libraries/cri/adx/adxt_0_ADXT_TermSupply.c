// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_TermSupply.c */
/* CRI ADX player: the end of the input.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"

/* Tells the decoder that no more data comes after what the input holds. */
// src: DW4 src/cri/adxt.c ADXT_TermSupply
void ADXT_TermSupply(AdxtObj *adxt) {
    ADXSJD_TermSupply(adxt->sjd);
}
