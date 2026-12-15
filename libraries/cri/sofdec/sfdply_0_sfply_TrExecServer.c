// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_TrExecServer.c */
/* CRI Sofdec handles: the elements' server step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* One server step of each element. */
// src: DW4 src/cri/sfdply.c sfply_TrExecServer
int sfply_TrExecServer(SfdPly *h) {
    return SFTRN_CallTrSetup(h, 2);
}
