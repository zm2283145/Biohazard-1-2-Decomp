// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdring.c */
/* CRI Sofdec time stamps (SFPTS): the memory of the video's queue.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdring.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfpts_SetupPtsQue(SfdRing *ring, char *buffer, int size);

/* Gives the video's buffer memory for its queue of time stamps. An invalid handle is an error. */
// src: DW4 src/cri/sfdring.c SFD_SetVideoPts
int SFD_SetVideoPts(void *sfd, void *data, int size) {
    SfdPly *h = sfd;
    if (data == 0 || size <= 0) {
        return 0;
    }
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000165);
    }
    sfpts_SetupPtsQue(&h->buf[1].u.ring.ptsque, data, size);
    return 0;
}
