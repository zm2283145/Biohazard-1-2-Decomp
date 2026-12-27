// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > cri > adx > adxt_0_ADXT_GetHdrLen_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/adxrna.h"

char E02080822_ADXT_GetHdrLen_parameter_error[48] = "E02080822 ADXT_GetHdrLen: parameter error";

/* Returns the length of the stream's header, 0 before playback is prepared, or -1 without a handle. */
// src: DW4 src/cri/adxt.c ADXT_GetHdrLen
int ADXT_GetHdrLen(AdxtObj *adxt)  {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080822_ADXT_GetHdrLen_parameter_error);
        return -1;
    }
    if (adxt->stat >= ADXT_STAT_PREP) {
        return ADXSJD_GetHdrLen(adxt->sjd);
    }
    return 0;
}
