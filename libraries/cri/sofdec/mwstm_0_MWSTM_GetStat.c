// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_GetStat.c */
/* CRI Sofdec file stream: its state.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* The stream's state. */
// src: DW4 src/cri/mwstm.c MWSTM_GetStat
int MWSTM_GetStat(AdxStmObj *stm) {
    return ADXSTM_GetStat(stm);
}
