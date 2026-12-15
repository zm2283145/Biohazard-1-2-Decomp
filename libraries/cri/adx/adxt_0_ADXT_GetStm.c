// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetStm.c */
/* CRI ADX player: its file stream.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"

/* The player's file stream. */
// src: DW4 src/cri/adxt.c ADXT_GetStm
AdxStmObj *ADXT_GetStm(AdxtObj *adxt) {
    return adxt->stm;
}
