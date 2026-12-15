// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdlib_0_sfd_ReportError.c */
/* CRI Sofdec library: reporting an error.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfd_RecordError(SfdErrInf *err, int code);

/* Records an error on the handle, whose state becomes negative, or without a handle on the library. Returns the
   code. */
// src: DW4 src/cri/sfdlib.c sfd_ReportError
int sfd_ReportError(void *sfd, int code) {
    SfdPly *hn = sfd;
    int ret = 0;

    if (code != 0) {
        if (hn == 0) {
            sfd_RecordError(&sfd_lib.err, code);
        } else {
            sfd_RecordError(&hn->err, code);
            if (hn->stat > 0) {
                hn->stat = -hn->stat;
            }
        }
        ret = code;
    }
    return ret;
}
