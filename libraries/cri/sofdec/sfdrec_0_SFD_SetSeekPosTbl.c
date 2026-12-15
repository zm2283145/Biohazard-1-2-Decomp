// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_SFD_SetSeekPosTbl.c */
/* CRI Sofdec seeking (SFSEE): the table of positions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Gives the seek record, which must be there, a table of positions. An invalid handle is an error. */
// src: DW4 src/cri/sfdrec.c SFD_SetSeekPosTbl
int SFD_SetSeekPosTbl(SfdPly *h, int value) {
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000152);
    }
    h->see.rec->delegate = value;
    return 0;
}
