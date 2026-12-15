// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_1_ADXT_SetDefKeyString.c */
/* CRI ADX player: the default key text.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"

/* Sets the key text of sounds without one of their own. */
// src: DW4 src/cri/adxt.c ADXT_SetDefKeyString
void ADXT_SetDefKeyString(char *str) {
    ADXSJD_SetDefExtString(str);
}
