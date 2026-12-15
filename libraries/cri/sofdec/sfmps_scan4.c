// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmps_scan4.c */
/* CRI Sofdec stream splitter: seeking, and how many streams were joined.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfmps_SetCustomPketLen(SfdPly *hn);
int sfmps_ReprocessHdr(SfdPly *hn, SfdMpsPrm *prm, SfdRecSys *rec);
SfdRecSys *sfmps_GetHd(SfdPly *hn);

/* Restores the header, the system headers and the first streams and times from the seek record. */
// src: DW4 src/cri/sfmps.c SFMPS_Seek
int SFMPS_Seek(SfdPly *hn) {
    SfdRecSys *rec = sfmps_GetHd(hn);
    SfdMpsPrm *prm;
    SfdTim *tim;
    int ret;

    if (rec == 0) {
        return 0;
    }
    if (rec->valid == 0) {
        return 0;
    }
    prm = hn->trn[1].hn.mps;
    SFHDS_ReprocessHdr(hn);
    sfmps_SetCustomPketLen(hn);
    tim = &hn->tim;
    ret = sfmps_ReprocessHdr(hn, prm, rec);
    if (ret == 0) {
        prm->firstVid = rec->stmidVid;
        prm->firstAud = rec->stmidAud;
        tim->baseTime = rec->scrBase;
        prm->startPts = rec->ptsMin;
    }
    return ret;
}

/* How many streams have been joined on to the first. */
// src: DW4 src/cri/sfmps.c SFMPS_GetConcatCnt
int SFMPS_GetConcatCnt(void *sfd) {
    SfdPly *hn = sfd;
    return hn->trn[1].hn.mps->nPics;
}
