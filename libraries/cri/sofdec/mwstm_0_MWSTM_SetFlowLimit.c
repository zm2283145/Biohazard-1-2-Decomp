// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_SetFlowLimit.c */
/* CRI Sofdec file stream: setting its limits.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Sets the stream's limits: a read starts below min bytes of data and takes at most max bytes. */
// src: DW4 src/cri/mwstm.c MWSTM_SetFlowLimit
void MWSTM_SetFlowLimit(AdxStmObj *stm, int min, int max) {
    if (stm != 0) {
        ADXSTM_SetBufSize(stm, min, max);
    }
}
