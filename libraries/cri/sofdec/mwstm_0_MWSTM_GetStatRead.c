// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_GetStatRead.c */
/* CRI Sofdec file stream: whether a read is going on.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Whether a read is going on. */
// src: DW4 src/cri/mwstm.c MWSTM_GetStatRead
int MWSTM_GetStatRead(AdxStmObj *stm) {
    return ADXSTM_GetReadFlg(stm);
}
