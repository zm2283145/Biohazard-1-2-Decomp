// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > cri > adx > adxt_0_ADXT_GetFmtBps_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/adxrna.h"

char E02080821_ADXT_GetFmtBps_parameter_error[48] = "E02080821 ADXT_GetFmtBps: parameter error";

/* Returns the stream's bits per sample, 0 before playback is prepared, or -1 without a handle. */
// src: DW4 src/cri/adxt.c ADXT_GetFmtBps
int ADXT_GetFmtBps(AdxtObj *adxt)  {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080821_ADXT_GetFmtBps_parameter_error);
        return -1;
    }
    if (adxt->stat >= ADXT_STAT_PREP) {
        return ADXSJD_GetFmtBps(adxt->sjd);
    }
    return 0;
}
