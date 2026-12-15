// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_SetSpeed.c */
/* CRI Sofdec handles: the playback speed.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Sets the playback speed, in thousandths. An invalid handle is an error. */
// src: DW4 src/cri/sfdply.c SFD_SetSpeed
int SFD_SetSpeed(void *sfd, int value) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000144);
    }
    SFTIM_SetSpeed(h, value);
    SFAOAP_SetSpeed(h, value);
    return 0;
}
