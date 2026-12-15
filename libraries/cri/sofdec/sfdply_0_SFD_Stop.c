// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_Stop.c */
/* CRI Sofdec handles: stopping a movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Stops the movie. An invalid handle is an error. */
// src: DW4 src/cri/sfdply.c SFD_Stop
int SFD_Stop(void *sfd) {
    SfdPly *h = sfd;
    int ret;

    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000133);
    }
    ret = SFPLY_Stop(h);
    h->pending = 1;
    return ret;
}
