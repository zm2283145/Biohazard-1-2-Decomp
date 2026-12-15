// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXM_ExecVint.c */
/* CRI ADX on the PS2: the vertical blank interrupt.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#include "cri/adx_ps2.h"

/* What the CRI libraries do in the vertical blank interrupt. */
// src: DW4 src/cri/adxps2.c ADXM_ExecVint
int ADXM_ExecVint(int arg) {
    return ADXPS2_ExecVint(arg);
}
