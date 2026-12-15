// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_SetFileRange.c */
/* CRI Sofdec file stream: giving it a part of a file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Closes the stream's file and gives it a range of sectors of another. */
// src: DW4 src/cri/mwstm.c MWSTM_SetFileRange
void MWSTM_SetFileRange(AdxStmObj *stm, char *fname, void *dir, int ofst, int nsct) {
    ADXSTM_ReleaseFileNw(stm);
    ADXSTM_BindFileNw(stm, fname, dir, ofst, nsct);
    ADXSTM_SetEos(stm, nsct);
}
