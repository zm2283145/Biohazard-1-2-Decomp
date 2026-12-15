// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_Destroy.c */
/* CRI Sofdec file stream: freeing one.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Frees a file stream. */
// src: DW4 src/cri/mwstm.c MWSTM_Destroy
void MWSTM_Destroy(AdxStmObj *stm) {
    ADXSTM_Destroy(stm);
}
