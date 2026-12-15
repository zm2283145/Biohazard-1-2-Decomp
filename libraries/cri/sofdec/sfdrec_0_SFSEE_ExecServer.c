// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_SFSEE_ExecServer.c */
/* CRI Sofdec seeking (SFSEE): its server step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfsee_ExecHeadAnaly(SfdPly *hn);
void sfsee_ExecFinAnaly(SfdPly *hn);

/* One server step of the seek record. */
// src: DW4 src/cri/sfdrec.c SFSEE_ExecServer
void SFSEE_ExecServer(void *sfd) {
    SfdPly *hn = sfd;
    if (hn->see.rec == 0) {
        return;
    }
    sfsee_ExecHeadAnaly(hn);
    sfsee_ExecFinAnaly(hn);
}
