// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmps_scan3.c */
/* CRI Sofdec stream splitter: handing on video and audio packets.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

enum {
    SFMPS_OUT_VIDEO = 0,
    SFMPS_OUT_AUDIO = 1,
    SFMPS_OUT_USER = 2,
    SFMPS_NO_CH = 8
};

int sfmps_AutoVchPlay(SfdPly *hn, int dflt);
int sfmps_CopyDstBuft(SfdPly *hn, int ch, unsigned char *data, int len, int pts);

/* Sends the packets of one stream id (0xBC to 0xFF) to a stream joint of the caller's, and calls cb for each packet
   that went in. */
// src: DW4 src/cri/sfmps.c SFD_SetStmObject
int SFD_SetElementOutSj(SfdPly *hn, int id, void *object, int (*cb)(void *obj, int arg), void *cbObj) {
    SfdMpsPrm *prm;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000171);
    }
    if ((unsigned int)(id - 0xBC) < 68) {
        prm = hn->trn[1].hn.mps;
        prm->object[id - 0xBC] = object;
        prm->stmCbObj = cbObj;
        prm->stmCb = cb;
    }
    return 0;
}

/* Hands one video packet to the video buffer, when it belongs to the chosen video stream (condition 29, or the one
   sfmps_AutoVchPlay picks). A change of stream waits for a sequence or group header. */
// src: DW4 src/cri/sfmps.c sfmps_CopyVideo
int sfmps_CopyVideo(SfdPly *hn, int stm, unsigned char *data, int len, int pts) {
    SfdTrnSlot *mps;
    SfdMpsPrm *prm;
    int sel;
    int ret;
    signed char *head = (signed char *)data;

    if (SFSET_GetCond(hn, SFD_COND_VIDEO) == 0) {
        return 1;
    }
    mps = &hn->trn[1];
    prm = mps->hn.mps;
    if (prm->videoCh == -1) {
        prm->videoCh = sfmps_AutoVchPlay(hn, stm);
    }
    if (prm->firstVid == -1) {
        prm->firstVid = stm;
    }
    sel = SFSET_GetCond(hn, 29);
    if (sel != -1) {
        if (SFSET_GetCond(hn, 55) != 0 ? stm < prm->lastVid : stm == prm->firstVid) {
            if (prm->videoCh != sel && len >= 4 && head[0] == 0 && head[1] == 0
                && (unsigned char)head[2] == 1 && ((unsigned char)head[3] == 0xB3 || (unsigned char)head[3] == 0xB8)) {
                prm->videoCh = sel;
            }
        }
    }
    prm->lastVid = stm;
    if (prm->videoCh != stm) {
        return 1;
    }
    len = SFMPVP_Put(hn, data, len);
    if (len <= 0) {
        return 0;
    }
    ret = sfmps_CopyDstBuft(hn, mps->bufOut[SFMPS_OUT_VIDEO], data, len, pts);
    if (ret != 1) {
        SFMPVP_Unput(hn, len);
    } else {
        SFMPVP_SearchPsc(hn, data, len);
    }
    return ret;
}

/* Hands one audio packet to the audio buffer, with its time stamp counted from the first, when it belongs to the
   chosen audio stream (condition 30, or the first one seen). */
// src: DW4 src/cri/sfmps.c sfmps_CopyAudio
int sfmps_CopyAudio(SfdPly *hn, int stm, unsigned char *data, int len, int pts) {
    SfdTrnSlot *mps;
    SfdMpsPrm *prm;
    int sel;

    if (SFSET_GetCond(hn, SFD_COND_AUDIO) == 0) {
        return 1;
    }
    mps = &hn->trn[1];
    prm = mps->hn.mps;
    if (prm->audioCh == -1) {
        prm->audioCh = stm;
    }
    if (prm->firstAud == -1) {
        prm->firstAud = stm;
    }
    sel = SFSET_GetCond(hn, 30);
    if (sel != -1) {
        if (SFSET_GetCond(hn, 55) != 0 ? stm < prm->lastAud : stm == prm->firstAud) {
            prm->audioCh = sel;
        }
    }
    prm->lastAud = stm;
    if (prm->audioCh != stm) {
        return 1;
    }
    if (pts >= 0) {
        prm->startPts = pts < prm->startPts ? pts : prm->startPts;
        prm->firstPts = pts < prm->firstPts ? pts : prm->firstPts;
        pts -= prm->startPts;
    }
    return sfmps_CopyDstBuft(hn, mps->bufOut[SFMPS_OUT_AUDIO], data, len, pts);
}
