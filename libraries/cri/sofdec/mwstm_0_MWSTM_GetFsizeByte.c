// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_GetFsizeByte.c */
/* CRI Sofdec file stream: the size of its file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* The size of the stream's file in bytes. */
// src: DW4 src/cri/mwstm.c MWSTM_GetFsizeByte
void MWSTM_GetFsizeByte(AdxStmObj *stm, int *len) {
    *len = ADXSTM_GetFileLen(stm);
}
