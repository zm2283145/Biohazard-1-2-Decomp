// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxps2_0_ADXM_GetLockLevel_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/adx_ps2.h"

extern int adxm_lock_level;

/* Returns the ADX manager's lock level. */
// src: DW4 src/cri/adxps2.c ADXM_GetLockLevel
int ADXM_GetLockLevel(void)  {
    return adxm_lock_level;
}
