// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_Create.c */
/* CRI Sofdec file stream: creating one.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Creates a file stream that reads into a stream joint. */
// src: DW4 src/cri/mwstm.c MWSTM_Create
AdxStmObj *MWSTM_Create(SfdSj *sj) {
    return ADXSTM_Create(sj, 0);
}
