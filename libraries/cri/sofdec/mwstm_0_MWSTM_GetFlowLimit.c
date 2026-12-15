// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_GetFlowLimit.c */
/* CRI Sofdec file stream: reading its limits.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* The stream's limits: a read starts below min bytes of data and takes at most max bytes. */
// src: DW4 src/cri/mwstm.c MWSTM_GetFlowLimit
void MWSTM_GetFlowLimit(AdxStmObj *stm, int *min, int *max) {
    ADXSTM_GetBufSize(stm, min, max);
}
