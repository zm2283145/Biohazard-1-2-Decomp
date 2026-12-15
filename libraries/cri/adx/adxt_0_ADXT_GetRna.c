// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetRna.c */
/* CRI ADX player: its sound output.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"

/* The player's sound output. */
// src: DW4 src/cri/adxt.c ADXT_GetRna
Ps2Rna *ADXT_GetRna(AdxtObj *adxt) {
    return adxt->rna;
}
