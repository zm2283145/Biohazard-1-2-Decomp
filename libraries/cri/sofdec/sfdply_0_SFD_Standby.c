// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_Standby.c */
/* CRI Sofdec handles: preparing a movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Prepares the movie without starting it. An invalid handle is an error. */
// src: DW4 src/cri/sfdply.c SFD_Standby
int SFD_Standby(void *sfd) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000143);
    }
    return SFPL2_Standby(h);
}
