// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdcond_scan2.c */
/* CRI Sofdec: the conditions a reset goes back to, reading a condition, the playback counts.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdcond.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfset_IsCondValid(SfdPly *hn, int index, int value);

/* Sets a condition the handle goes back to on a reset. */
// src: DW4 src/cri/sfdcond.c sfset_SetUsrCond
void sfset_SetUsrCond(SfdPly *hn, int index, int value) {
    if (sfset_IsCondValid(hn, index, value) != 0) {
        hn->cond2[index] = value;
    }
}

/* A condition the handle uses now. */
// src: DW4 src/cri/sfdcond.c SFSET_GetCond
int SFSET_GetCond(void *sfd, int index) {
    SfdPly *hn = sfd;
    return hn->cond[index];
}

/* The counts of a movie's playback. An invalid handle is an error. */
// src: DW4 src/cri/sfdcond.c SFD_GetPlyInf
int SFD_GetPlyInf(void *sfd, SfdPlyInf *out) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000119);
    }
    *out = hn->plyInf;
    return 0;
}
