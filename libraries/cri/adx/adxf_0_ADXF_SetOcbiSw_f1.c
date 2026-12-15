// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxf_0_ADXF_SetOcbiSw_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define adxf_dcache_sw adxf_ocbi_fg
#include "cri/cri_adxf.h"

extern int adxf_dcache_sw;

/* Stores the switch adxf_ocbi_fg. */
// src: DW4 src/cri/adxf.c ADXF_SetOcbiSw
void ADXF_SetOcbiSw(int sw)  {
    adxf_dcache_sw = sw;
}
