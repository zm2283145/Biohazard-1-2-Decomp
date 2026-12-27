// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > cri > adx > adxt_0_ADXT_SetLpFlg_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/adxrna.h"

char E02080828_ADXT_SetLpFlg_parameter_error[48] = "E02080828 ADXT_SetLpFlg: parameter error";

/* Switches looping on or off. */
// src: DW4 src/cri/adxt.c ADXT_SetLpFlg
void ADXT_SetLpFlg(AdxtObj *adxt, int flg)  {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080828_ADXT_SetLpFlg_parameter_error);
        return;
    }
    adxt->lpflg = flg;
}
