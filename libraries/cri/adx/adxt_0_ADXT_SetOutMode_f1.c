// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxt_0_ADXT_SetOutMode_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define ADXRNA_SetOutMode func_0012C628
#include "cri/adxrna.h"

/* Passes the output mode on to func_0012C628. */
// src: DW4 src/cri/adxt.c ADXT_SetOutMode
void ADXT_SetOutMode(int mode)  {
    ADXRNA_SetOutMode(mode);
}
