// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdlib_0_SFD_GetErrInf.c */
/* CRI Sofdec library: reading an error record.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* The error record of a handle, or of the library. An invalid handle is an error. */
// src: DW4 src/cri/sfdlib.c SFD_GetErrInf
int SFD_GetErrInf(SfdPly *hn, SfdErrInf *out) {
    if (hn == 0) {
        *out = sfd_lib.err;
    } else {
        if (SFLIB_CheckHn(hn) != 0) {
            return sfd_ReportError(0, 0xFF000102);
        }
        *out = hn->err;
    }
    return 0;
}
