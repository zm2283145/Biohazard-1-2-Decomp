// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXM_IsSetupThrd.c */
/* CRI ADX on the PS2: whether the threads are there.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#define adxm_setup_count adxm_init_level
#include "cri/adx_ps2.h"

extern int adxm_setup_count;

/* Whether the CRI threads have been set up. */
// src: DW4 src/cri/adxps2.c ADXM_IsSetupThrd
int ADXM_IsSetupThrd(void) {
    return adxm_setup_count != 0;
}
