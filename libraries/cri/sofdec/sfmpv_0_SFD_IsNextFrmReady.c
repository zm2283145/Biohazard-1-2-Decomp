// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_0_SFD_IsNextFrmReady.c */
/* CRI Sofdec video: whether the next frame is there.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int SFMPVF_IsNextFrmReady(SfdPly *player);

/* Whether a decoded frame is ready to follow the one on screen. */
// src: DW4 src/cri/sfmpv.c SFD_IsNextFrmReady
int SFD_IsNextFrmReady(void *sfd) {
    SfdPly *player = sfd;
    if (SFLIB_CheckHn(player) != 0) {
        sfd_ReportError(0, 0xFF000183);
        return 0;
    }
    return SFMPVF_IsNextFrmReady(player);
}
