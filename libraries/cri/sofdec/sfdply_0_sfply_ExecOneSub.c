// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_ExecOneSub.c */
/* CRI Sofdec handles: the server step's calls.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfply_TrExecServer(SfdPly *h);

/* Runs the elements and the seek record's part of a server step. */
// src: DW4 src/cri/sfdply.c sfply_ExecOneSub
void sfply_ExecOneSub(SfdPly *h) {
    sfply_TrExecServer(h);
    SFSEE_ExecServer(h);
}
