// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_SetAutoRcvr.c */
/* CRI ADX player: what it does after an error.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"

/* Sets what the player does after an error (AdxtRmode). */
// src: DW4 src/cri/adxt.c ADXT_SetAutoRcvr
void ADXT_SetAutoRcvr(AdxtObj *adxt, int rmode) {
    adxt->autorcvr = rmode;
}
