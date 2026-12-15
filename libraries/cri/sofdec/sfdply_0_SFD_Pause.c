// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_Pause.c */
/* CRI Sofdec handles: pausing.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int SFPL2_Pause(SfdPly *h, unsigned int mode);

/* Pauses the movie, moves a paused one a frame on when called again, or lets it go on. An invalid handle is an
   error. */
// src: DW4 src/cri/sfdply.c SFD_Pause
int SFD_Pause(void *sfd, int sw) {
    SfdPly *h = sfd;
    int mode;
    int pause;
    int ret;

    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000142);
    }
    pause = h->pause;
    if (sw == 0) {
        if (pause == 0) {
            return 0;
        }
        mode = 0;
    } else if (pause == 0) {
        mode = 1;
    } else {
        mode = 2;
    }
    h->pause = sw;
    ret = SFPL2_Pause(h, mode);
    h->pending = 1;
    return ret;
}
