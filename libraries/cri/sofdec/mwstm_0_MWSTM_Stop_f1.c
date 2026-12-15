// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > mwstm_0_MWSTM_Stop_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/adxstm.h"

/* Stops a stream and releases its file. */
// src: DW4 src/cri/mwstm.c MWSTM_Stop
void MWSTM_Stop(AdxStmObj *stm)  {
    ADXSTM_Stop(stm);
    ADXSTM_ReleaseFile(stm);
}
