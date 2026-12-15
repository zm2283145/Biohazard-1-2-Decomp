// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFPL2_Standby.c */
/* CRI Sofdec handles: asking for the prepared state.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Asks for the prepared state. */
// src: DW4 src/cri/sfdply.c SFPL2_Standby
int SFPL2_Standby(void *sfd) {
    SfdPly *h = sfd;
    h->reqStat = 3;
    return 0;
}
