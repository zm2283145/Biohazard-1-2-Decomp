// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_IsFsStatErr.c */
/* CRI Sofdec file stream: whether it has failed.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Whether the stream has failed. */
// src: DW4 src/cri/mwstm.c MWSTM_IsFsStatErr
int MWSTM_IsFsStatErr(AdxStmObj *stm) {
    return ADXSTM_GetStat(stm) == ADXSTM_STAT_ERROR;
}
