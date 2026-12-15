// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_ReqStart.c */
/* CRI Sofdec file stream: starting it.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Asks the stream to start reading. */
// src: DW4 src/cri/mwstm.c MWSTM_ReqStart
int MWSTM_ReqStart(AdxStmObj *stm) {
    return ADXSTM_Start(stm);
}
