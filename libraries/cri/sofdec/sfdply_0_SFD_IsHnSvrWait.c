// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_IsHnSvrWait.c */
/* CRI Sofdec handles: whether the server has nothing to do for one.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Whether the server has nothing to do for a handle: its movie is not going on, or nothing has changed. */
// src: DW4 src/cri/sfdply.c SFD_IsHnSvrWait
int SFD_IsHnSvrWait(void *sfd) {
    SfdPly *h = sfd;
    if (h->stat < 1 || h->stat > 4) {
        return 1;
    }
    return h->pending == 0;
}
