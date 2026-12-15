// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_InitTmrInf.c */
/* CRI Sofdec handles: clearing the server statistics.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mps_ob.h" /* Outbreak's layout */

/* Clears the server statistics. */
// src: DW4 src/cri/sfdply.c sfply_InitTmrInf
void sfply_InitTmrInf(SfdTmrInf *tmr) {
    SfdTsum *e;
    int i;
    UTY_MemsetDword(tmr, 0, sizeof(SfdTmrInf) / 4);
    e = tmr->tsum;
    for (i = 4; i >= 0; i--) {
        SFTMR_InitTsum(e++);
    }
    SFTMR_InitTsum(&tmr->tsum[5]);
}
