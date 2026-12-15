// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetOutMode.c */
/* CRI ADX sound output: dropping samples.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/adxrna.h"

/* Drops up to nsmpl samples that wait in the output; returns how many. (DW4's ADXT_GetOutMode has the same code
   around another call.) */
// src: DW4 src/cri/adxt.c ADXT_GetOutMode
int ADXRNA_DiscardData(Ps2Rna *rna, int nsmpl) {
    return PS2RNA_DiscardData(rna, nsmpl);
}
