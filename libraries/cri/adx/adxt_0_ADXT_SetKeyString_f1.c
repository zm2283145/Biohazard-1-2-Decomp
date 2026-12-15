// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxt_0_ADXT_SetKeyString_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/adxrna.h"

extern char E02080860_ADXT_SetKeyString_parameter_error[];

/* Sets the key text of the handle's stream. */
// src: DW4 src/cri/adxt.c ADXT_SetKeyString
void ADXT_SetKeyString(AdxtObj *adxt, char *str)  {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080860_ADXT_SetKeyString_parameter_error);
        return;
    }
    ADXSJD_SetExtString(adxt->sjd, str);
}
