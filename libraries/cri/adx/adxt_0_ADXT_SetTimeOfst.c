// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_SetTimeOfst.c */
/* CRI ADX player: the time offset and the seamless link switch.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
/* likely: ADXT_SetLnkSw (high; DW4's handle member and the order of its functions) */
#define ADXT_SetLnkSw set_ADXT_seamless_next_header_scan_flag
#include "cri/cri_adxt.h"

/* Sets a number that is added to the time played. */
// src: DW4 src/cri/adxt.c ADXT_SetTimeOfst
void ADXT_SetTimeOfst(AdxtObj *adxt, int ofst) {
    adxt->time_ofst = ofst;
}

/* Sets the seamless link switch. */
void ADXT_SetLnkSw(AdxtObj *adxt, int sw) {
    adxt->lnkflg = sw;
}
