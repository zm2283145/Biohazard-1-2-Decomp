// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetLnkSw.c */
/* CRI ADX player: the seamless link switch.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"

/* The seamless link switch. */
// src: DW4 src/cri/adxt.c ADXT_GetLnkSw
int ADXT_GetLnkSw(AdxtObj *adxt) {
    return adxt->lnkflg;
}
