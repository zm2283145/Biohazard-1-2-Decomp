// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetTimeReal.c */
/* CRI ADX player: the time played, in hundredths of a second.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"

/* The time played in hundredths of a second. */
// src: DW4 src/cri/adxt.c ADXT_GetTimeReal
int ADXT_GetTimeReal(AdxtObj *adxt) {
    int ncount;
    int tscale;

    ADXT_GetTime(adxt, &ncount, &tscale);
    return (float)ncount / (float)tscale * 100.0f;
}
