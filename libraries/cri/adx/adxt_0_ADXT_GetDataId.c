// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetDataId.c */
/* CRI ADX player: the data ID.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"

/* The data ID in the header; 0 without one. */
// src: DW4 src/cri/adxt.c ADXT_GetDataId
char *ADXT_GetDataId(AdxtObj *adxt) {
    return ADXSJD_GetDataId(adxt->sjd);
}
