// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_1.c */
/* CRI Sofdec file stream: its server step and stopping it.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Does nothing: the file streams are run by ADX's own server. */
// src: DW4 src/cri/mwstm.c MWSTM_ExecServer
void MWSTM_ExecServer(void) {
}

/* Asks the stream to stop and to close its file, without waiting. */
// src: DW4 src/cri/mwstm.c MWSTM_ReqStop
void MWSTM_ReqStop(AdxStmObj *stm) {
    ADXSTM_StopNw(stm);
    ADXSTM_ReleaseFileNw(stm);
}
