// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_AddWritePtr.c */
/* CRI Sofdec handles: data was supplied.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Says how many bytes were written at the place SFD_GetWritePtr gave. An invalid handle is an error. */
// src: DW4 src/cri/sfdply.c SFD_AddWritePtr
int SFD_AddWritePtr(void *sfd, int a, int b) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000135);
    }
    return SFTRN_CallTrtTrif(h, 0, 10, a, b);
}
