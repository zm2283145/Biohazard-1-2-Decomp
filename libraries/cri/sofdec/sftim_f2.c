// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sftim_f2.c */
/* CRI Sofdec timer: the function that decides about skipping.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Sets the function that decides whether a picture is skipped. An invalid handle is an error. */
// src: DW4 src/cri/sftim.c SFD_SetUsrIsSkipFn
int SFD_SetUsrIsSkipFn(void *sfd, SfdIsSkipFn fn) {
    SfdPly *hn = sfd;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000124);
    }
    hn->tim.isSkipFn = fn;
    return 0;
}
