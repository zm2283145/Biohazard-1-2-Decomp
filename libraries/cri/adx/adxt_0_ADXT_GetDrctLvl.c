// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetDrctLvl.c */
/* CRI ADX sound output: the balance and the bits per sample.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#define ADXRNA_GetOutBalance func_0012C5D0
#include "cri/adxrna.h"

/* The balance of an output, which is always 0: the PS2 version has none. (DW4's ADXT_GetDrctLvl has the same code.) */
// src: DW4 src/cri/adxt.c ADXT_GetDrctLvl
int ADXRNA_GetOutBalance(Ps2Rna *rna) {
    return 0;
}

/* The bits per sample the output plays. */
int ADXRNA_GetBitPerSmpl(void) {
    return PS2RNA_GetBitPerSmpl();
}
