// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_scan3.c */
/* CRI Sofdec handles: getting a frame.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* The frame to show now, or none. An invalid handle is an error. */
// src: DW4 src/cri/sfdply.c SFD_GetFrm
int SFD_GetFrm(void *sfd, int *out) {
    SfdPly *h = sfd;
    int result;
    int value;

    *out = 0;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000136);
    }
    result = SFTRN_CallTrtTrif(h, 6, 11, (int)out, 0);
    value = *out;
    if (value != 0) {
        h->plyInf.frmOut = 1;
    }
    return result;
}
