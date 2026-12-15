// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_SetFname.c */
/* CRI Sofdec file stream: giving it a file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Closes the stream's file and gives it another, the whole of it. */
// src: DW4 src/cri/mwstm.c MWSTM_SetFname
void MWSTM_SetFname(AdxStmObj *stm, char *fname) {
    ADXSTM_ReleaseFileNw(stm);
    ADXSTM_BindFileNw(stm, fname, 0, 0, ADXSTM_NO_MAXSCT);
    ADXSTM_SetEos(stm, ADXSTM_NO_MAXSCT);
}
