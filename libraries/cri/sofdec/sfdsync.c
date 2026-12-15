// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdsync.c */
/* CRI Sofdec joined files (SFCON): playing several files as one.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdsync.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Has the movie go on with the next file when one ends. An invalid handle is an error. */
// src: DW4 src/cri/sfdsync.c SFD_SetConcatPlay
int SFD_SetConcatPlay(void *sfd) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000161);
    }
    SFSET_SetCond(hn, SFD_COND_LNKSTM, 1);
    return 0;
}

/* Whether several files are played as one. */
// src: DW4 src/cri/sfdsync.c SFCON_IsEndcodeSkip
int SFCON_IsEndcodeSkip(void *sfd) {
    SfdPly *hn = sfd;
    return SFSET_GetCond(hn, SFD_COND_LNKSTM) != 0;
}

/* Whether the end code of a system stream is passed over. */
// src: DW4 src/cri/sfdsync.c SFCON_IsSystemEndcodeSkip
int SFCON_IsSystemEndcodeSkip(void *sfd) {
    SfdPly *hn = sfd;
    if (SFSET_GetCond(hn, SFD_COND_LNKSTM) != 0 || SFSET_GetCond(hn, SFD_COND_SUPPLY_END) != 0) {
        return 1;
    }
    return 0;
}

/* Whether the end code of a video stream is passed over. */
// src: DW4 src/cri/sfdsync.c SFCON_IsVideoEndcodeSkip
int SFCON_IsVideoEndcodeSkip(void *sfd) {
    SfdPly *hn = sfd;
    if (SFSET_GetCond(hn, SFD_COND_LNKSTM) != 0 || SFSET_GetCond(hn, SFD_COND_DECODE_END) != 0) {
        return 1;
    }
    return 0;
}
