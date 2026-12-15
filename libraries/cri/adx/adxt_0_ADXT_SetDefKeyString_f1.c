// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxt_0_ADXT_SetDefKeyString_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define ADXSJD_SetDefExtString ADX_SetDecodeSteAsMonoSw
#include "cri/adxsjd.h"

/* ADXT_SetOutputMono in Outbreak: passes the mono switch, here named str, to ADX_SetDecodeSteAsMonoSw. The donor's
   ADXT_SetDefKeyString has the same code for a key text. */
// src: DW4 src/cri/adxt.c ADXT_SetDefKeyString
void ADXT_SetDefKeyString(char *str) __asm__("ADXT_SetOutputMono");

void ADXT_SetDefKeyString(char *str)  {
    ADXSJD_SetDefExtString(str);
}
