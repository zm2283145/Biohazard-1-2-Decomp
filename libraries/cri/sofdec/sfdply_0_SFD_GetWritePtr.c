// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_GetWritePtr.c */
/* CRI Sofdec handles: where to supply data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Where the next data of the movie goes. An invalid handle is an error. */
// src: DW4 src/cri/sfdply.c SFD_GetWritePtr
int SFD_GetWritePtr(void *sfd, SfdBufStat *inf) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000134);
    }
    return SFTRN_CallTrtTrif(h, 0, 9, (int)inf, 0);
}
