// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfmps_f2.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define SFMPS_GetConcatCnt Sofdec_get_program_context_counter14_candidate
#include "cri/mps_ob.h" /* Outbreak's layout */
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mwply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/sfdply.h"
#include "cri/mps.h"
#include "cri/mcp.h"
#include "cri/sfd.h"

SfdRecSys *sfmps_GetHd(SfdPly *hn);

/* The picture record in the work record, until the stream has delivered its first picture. */
// src: DW4 src/cri/sfmps.c sfmps_GetHd
SfdRecSys *sfmps_GetHd(SfdPly *hn)  {
    if (hn->see.rec == 0) {
        return 0;
    }
    if (SFMPS_GetConcatCnt(hn) > 0) {
        return 0;
    }
    return &hn->see.rec->sys;
}

int SFMPS_GetConcatCnt(void *sfd);

/* Completes the seek record's system analysis once the first time stamp is known. The code is the shared
   sfmps_scan2.c's; File 2 needs its own copy because the shared one is bound to the shared sfmps_GetHd. */
void sfmps_UpdateOther(SfdPly *hn) {
    SfdRecSys *sys = sfmps_GetHd(hn);
    SfdMpsPrm *prm;
    SfdTim *tim;
    SfdMvInf *inf;

    if (sys == 0) {
        return;
    }
    prm = hn->trn[1].hn.mps;
    inf = &hn->mvInf;
    tim = &hn->tim;
    if (prm->firstPts == 0x7FFFFFFF) {
        return;
    }
    tim->ofsTime = prm->firstPts - sys->ptsMin;
    if (sys->valid != 0) {
        return;
    }
    sys->time = inf->muxRate * 50;
    sys->unit = inf->fixedFlag;
    sys->nvid = prm->videoBound;
    sys->naud = prm->audioBound;
    sys->scrBase = tim->baseTime;
    sys->ptsMin = prm->startPts;
    sys->stmidVid = prm->firstVid;
    sys->stmidAud = prm->firstAud;
}

