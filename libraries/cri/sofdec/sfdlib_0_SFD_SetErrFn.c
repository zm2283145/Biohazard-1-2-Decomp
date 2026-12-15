// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdlib_0_SFD_SetErrFn.c */
/* CRI Sofdec library: the function errors are reported to.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfd_SetErrFn(SfdErrInf *err, SfdErrFn func, void *obj);

/* Sets the function a handle's errors, or the library's, are reported to. An invalid handle is an error. */
// src: DW4 src/cri/sfdlib.c SFD_SetErrFn
int SFD_SetErrFn(void *sfd, SfdErrFn func, void *obj) {
    SfdPly *hn = sfd;

    if (hn == 0) {
        sfd_SetErrFn(&sfd_lib.err, func, obj);
    } else {
        if (SFLIB_CheckHn(hn) != 0) {
            return sfd_ReportError(0, 0xFF000101);
        }
        sfd_SetErrFn(&hn->err, func, obj);
    }
    return 0;
}
