// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_SFD_SetSeekPos.c */
/* CRI Sofdec seeking (SFSEE): the position the data starts at.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Puts the position the data will start at into the seek record, if there is one. An invalid handle is an error. */
// src: DW4 src/cri/sfdrec.c SFD_SetSeekPos
void SFD_SetSeekPos(void *sfd, int offset) {
    SfdPly *hn = sfd;
    SfdRec *record;
    if (SFLIB_CheckHn(hn) != 0) {
        sfd_ReportError(0, 0xFF00015C);
        return;
    }
    record = hn->see.rec;
    if (record != 0) {
        record->seekpos = offset;
    }
}
