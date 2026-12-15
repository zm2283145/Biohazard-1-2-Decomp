// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_SFD_Seek.c */
/* CRI Sofdec seeking (SFSEE): starting at another time.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Stops the movie and has its elements get ready to start at another time, with the header and the rates in the seek
   record. Nothing without a record. An invalid handle is an error. */
// src: DW4 src/cri/sfdrec.c SFD_Seek
void SFD_Seek(SfdPly *hn, SfdRecSub *settings) {
    SfdRec *timing;
    if (SFLIB_CheckHn(hn) != 0) {
        sfd_ReportError(0, 0xFF000158);
        return;
    }
    timing = hn->see.rec;
    if (timing == 0) {
        return;
    }
    if (SFPLY_Stop(hn) != 0) {
        return;
    }
    SFSET_SetCond(hn, 47, 0);
    if (timing->id3512 == 0) {
        SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
    }
    if (timing->id3516 == 0) {
        SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
    }
    hn->see.sub = *settings;
    SFTRN_CallTrSetup(hn, 13);
}
