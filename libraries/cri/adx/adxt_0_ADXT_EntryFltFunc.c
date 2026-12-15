// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_EntryFltFunc.c */
/* CRI ADX player: the function that sees the samples.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"

/* Registers the function that is shown the decoded samples before they go to the output. */
// src: DW4 src/cri/adxt.c ADXT_EntryFltFunc
void ADXT_EntryFltFunc(AdxtObj *adxt, AdxtFltFunc func, void *obj) {
    ADXSJD_EntryFltFunc(adxt->sjd, func, obj);
}
