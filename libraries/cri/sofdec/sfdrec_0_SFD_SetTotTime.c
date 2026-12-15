// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_SFD_SetTotTime.c */
/* CRI Sofdec seeking (SFSEE): the length of the movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfsee_UpdateEByteRate(SfdPly *hn);

/* Puts the length of the movie into the seek record, if there is one, and works out the rate it uses again. An invalid
   handle is an error. */
// src: DW4 src/cri/sfdrec.c SFD_SetTotTime
int SFD_SetTotTime(void *sfd, int divisor, int scale) {
    SfdPly *hn = sfd;
    SfdRec *timing;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF00015A);
    }
    timing = hn->see.rec;
    if (timing == 0) {
        return 0;
    }
    timing->tottime = divisor;
    timing->tunit = scale;
    sfsee_UpdateEByteRate(hn);
    return 0;
}
