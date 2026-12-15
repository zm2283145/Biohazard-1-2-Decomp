// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_Destroy.c */
/* CRI Sofdec handles: freeing one.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

extern SfdPly *sfply_handles[8];

int sfply_TrDestroy(SfdPly *h);

/* Stops a movie and frees its handle. An invalid handle is an error. */
// src: DW4 src/cri/sfdply.c SFD_Destroy
int SFD_Destroy(void *sfd) {
    SfdPly *h = sfd;
    int result;
    int i;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000131);
    }
    SFPLY_Stop(h);
    SFHDS_FinishFhd(&h->hdr);
    SFBUF_DestroySj(h);
    result = sfply_TrDestroy(h);
    for (i = 0; i < 8; i++) {
        if (sfply_handles[i] == h) {
            sfply_handles[i] = 0;
        }
    }
    return result;
}
