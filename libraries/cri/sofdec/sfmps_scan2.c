// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmps_scan2.c */
/* CRI Sofdec stream splitter: the entries of its module table that do nothing, the movie's stream information and the
   seek record.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mps_ob.h" /* Outbreak's layout */

/* The splitter's input buffer. */
// src: DW4 src/cri/sfmps.c sfmps_GetSupSj
SfdBufInf *sfmps_GetSupSj(SfdPly *hn) {
    return &hn->buf[hn->trn[1].bufIn].u.ring.sup;
}

/* Outbreak's MPS_GetSysHd is DW4's MPS_GetSysHdOfKind. */
int MPS_GetSysHdOfKind(MpsHn *mps, MpsSysHd *out, int kind) __asm__("MPS_GetSysHd");

/* Takes the mux rate, the fixed flag and the numbers of streams over into the movie's information. */
// src: DW4 src/cri/sfmps.c sfmps_SetMvInf
void sfmps_SetMvInf(SfdPly *hn) {
    SfdMvInf *inf = &hn->mvInf;
    SfdMpsPrm *prm = hn->trn[1].hn.mps;
    MpsHn *mps = prm->mps;
    MpsPackHd pack;
    MpsSysHd sys;

    MPS_GetPackHd(mps, &pack);
    if (pack.muxRate > 0) {
        inf->muxRate = pack.muxRate;
    }
    MPS_GetSysHdOfKind(mps, &sys, 1);
    if (sys.fixedFlag != -1) {
        inf->fixedFlag = sys.fixedFlag;
    }
    if (inf->audioBound == -1) {
        inf->audioBound = prm->audioBound;
    }
    if (inf->videoBound == -1) {
        inf->videoBound = prm->videoBound;
    }
}

/* Standby needs nothing of the splitter. */
// src: DW4 src/cri/sfmps.c SFMPS_Standby
int SFMPS_Standby(void) {
    return 0;
}

/* Starting needs nothing of the splitter. */
// src: DW4 src/cri/sfmps.c SFMPS_Start
int SFMPS_Start(void) {
    return 0;
}

/* Stopping needs nothing of the splitter. */
// src: DW4 src/cri/sfmps.c SFMPS_Stop
int SFMPS_Stop(void) {
    return 0;
}

/* Pausing needs nothing of the splitter. */
// src: DW4 src/cri/sfmps.c SFMPS_Pause
int SFMPS_Pause(void) {
    return 0;
}

/* Reports an error: the splitter's buffers are not reached through the module table. */
// src: DW4 src/cri/sfmps.c SFMPS_GetWrite
void SFMPS_GetWrite(SfdPly *hn) {
    sfd_ReportError(hn, 0xFF000D0B);
}

/* Reports the same error. */
// src: DW4 src/cri/sfmps.c SFMPS_AddWrite
void SFMPS_AddWrite(SfdPly *hn) {
    sfd_ReportError(hn, 0xFF000D0B);
}

/* Reports the same error. */
// src: DW4 src/cri/sfmps.c SFMPS_GetRead
void SFMPS_GetRead(SfdPly *hn) {
    sfd_ReportError(hn, 0xFF000D0B);
}

/* Reports the same error. */
// src: DW4 src/cri/sfmps.c SFMPS_AddRead
void SFMPS_AddRead(SfdPly *hn) {
    sfd_ReportError(hn, 0xFF000D0B);
}

/* Would set a packet length of the movie's own: empty in this version. */
// src: DW4 src/cri/sfmps.c sfmps_SetCustomPketLen
void sfmps_SetCustomPketLen(SfdPly *hn) {
}

/* The system part of the seek record; none once another stream has been joined on. */
// src: DW4 src/cri/sfmps.c sfmps_GetHd
SfdRecSys *sfmps_GetHd(SfdPly *hn) {
    if (hn->see.rec == 0) {
        return 0;
    }
    if (SFMPS_GetConcatCnt(hn) > 0) {
        return 0;
    }
    return &hn->see.rec->sys;
}

/* Completes the system part of the seek record once the first time stamp is known (DW4's version is empty). */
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

#ifndef VERSION_F2   /* File 2's is in sfd_mps_f2.c */
int SFMPS_Init();
int SFMPS_Finish();
int SFMPS_ExecServer();
int SFMPS_Create();
int SFMPS_Destroy();
int SFMPS_Seek();

/* the stream splitter's functions, as the playback server calls them */
void *sfmps_handler[14] = {
    SFMPS_Init, SFMPS_Finish, SFMPS_ExecServer, SFMPS_Create, SFMPS_Destroy,
    SFMPS_Standby, SFMPS_Start, SFMPS_Stop, SFMPS_Pause, SFMPS_GetWrite,
    SFMPS_AddWrite, SFMPS_GetRead, SFMPS_AddRead, SFMPS_Seek,
};
#endif
