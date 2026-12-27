// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sfmpvps2_scan.c */
/* CRI Sofdec video on the PlayStation 2 (SFMPVP): decoding pictures with Sony's MPEG library, if that is switched on.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpvps2.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mpv_ob.h" /* Outbreak's layout */
#include "sdk/libmpeg.h"

extern int sfmpvp_scempeg_useflag;
void sfmpvp_ConsumePsc(SfdPly *player);
int mpegError(sceMpeg *mp, sceMpegCbDataError *cbdata, SfdPly *player);
int sfmpvps2_ExecIpu(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *player);
int mpegStopDMA(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *player);
int mpegRestartDMA(int unused0, int unused1, SfdPly *player);
int viBufCreate(SfdIpuStream *stream, void *base, void *address, int sectors, SfdIpuEntry *entries, int entryCount);
int viBufAddDMA(SfdIpuStream *stream);
int viBufUnput(SfdIpuStream *stream, int count);
int viBufStopDMA(SfdIpuStream *stream);
int viBufRestartDMA(SfdIpuStream *stream);
int viBufDelete(SfdIpuStream *stream);
int sfmpvp_PutVibuf(SfdIpuStream *stream, char *src, int pos);
void sfmpvp_SaveMpvp(SfdPly *player);
void sfmpvp_RestoreMpvp(SfdPly *player);

void viBufFlush(SfdIpuStream *stream);

char D_00222598[24] = {
    0, 0, 1, -73, 0, 0, 1, -73, 0, 0, 1, -73, 0, 0, 1, -73, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* Whether the handle decodes with Sony's MPEG library. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_IsSceMpegUsed
int SFMPVP_IsSceMpegUsed(void *sfd) {
    SfdPly *player = sfd;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    return mpv->ipu.enabled != 0;
}

/* The state of the input ring in bytes: its size, the write position, the read position and how much it holds. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_GetViBufInf
void SFMPVP_GetViBufInf(SfdPly *player, int *bytes, int *position, int *start, int *end) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdIpuStream *stream = &mpv->ipu.stream;
    *bytes = stream->bytes;
    *start = stream->headSct << 11;
    *position = (((stream->headSct + stream->queuedSct) << 11) + stream->restBytes) % stream->bytes;
    *end = (stream->queuedSct << 11) + stream->restBytes;
}

/* Sets up Sony's decoder and its input ring in the memory for reference frames; a handle that is only being reset
   takes the kept decoder state back. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_Create
void SFMPVP_Create(void *sfd) {
    SfdPly *player = sfd;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdMpvCond *cond = &mpv->cond;
    SfdIpuCtl *ctl = &mpv->ipu;
    sceMpeg *mpeg = &ctl->mpeg;
    sceMpegCbDataError *error = &ctl->error;
    int size;
    int work;
    int vibuf;
    int ring;
    int tags;
    int vibufArea;

    if (sfmpvp_scempeg_useflag == 0) {
        ctl->enabled = 0;
        return;
    }
    size = cond->max_width * cond->max_height * 9 / 2 + 10240;
    if (mpv->work.w[0] == 0) {
        mpv->work.w[0] = ((int)cond->rfb_adr + 63) & ~63;
        vibufArea = (mpv->work.w[0] + size + 63) & ~63;
        mpv->work.w[1] = vibufArea;
    } else {
        mpv->work.w[0] = (mpv->work.w[0] + 63) & ~63;
        vibufArea = (mpv->work.w[1] + 63) & ~63;
        mpv->work.w[1] = vibufArea;
    }
    vibuf = mpv->work.w[1];
    work = mpv->work.w[0];
    ring = (vibuf + 0x80000 + 63) & ~63;
    tags = (ring + 0x1010 + 63) & ~63;
    if (SFPLY_GetResetFlg() != 1) {
        sceMpegCreate(mpeg, (unsigned char *)work, size);
        sceMpegAddCallback(mpeg, sceMpegCbError, (sceMpegCallback)mpegError, player);
        sceMpegAddCallback(mpeg, sceMpegCbNodata, (sceMpegCallback)sfmpvps2_ExecIpu, player);
        sceMpegAddCallback(mpeg, sceMpegCbStopDMA, (sceMpegCallback)mpegStopDMA, player);
        sceMpegAddCallback(mpeg, sceMpegCbRestartDMA, (sceMpegCallback)mpegRestartDMA, player);
    } else {
        sfmpvp_RestoreMpvp(player);
    }
    viBufCreate(&ctl->stream, (void *)vibuf, (void *)ring, 256, (SfdIpuEntry *)tags, 512);
    viBufAddDMA(&ctl->stream);
    viBufStopDMA(&ctl->stream);
    ctl->enabled = 1;
    ctl->tail0 = 0;
    ctl->tail1 = 0;
    ctl->tail2 = 0;
    error->type = (sceMpegCbType)-1;
    error->errMessage = 0;
    ctl->pscNext = 0;
    ctl->pscFound = 0;
    ctl->pscCount = 0;
    ctl->endRequest = 0;
    ctl->endSent = 0;
    ctl->stopped = 0;
    ctl->value = 0;
}

/* The text of the last error Sony's decoder reported. */
// src: DW4 src/cri/sfmpvps2.c SFD_GetSceErrMessage
char *SFD_GetSceErrMessage(void *sfd) {
    SfdPly *player = sfd;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    return mpv->ipu.error.errMessage;
}

/* Frees the ring and Sony's decoder; a handle that is only being reset keeps the decoder state. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_Destroy
void SFMPVP_Destroy(void *sfd) {
    SfdPly *player = sfd;
    SfdMpv *mpv;
    if (SFMPVP_IsSceMpegUsed(player)) {
        mpv = player->trn[2].hn.mpv;
        viBufDelete(&mpv->ipu.stream);
        if (SFPLY_GetResetFlg() != 1) {
            sceMpegDelete(&mpv->ipu.mpeg);
        } else {
            sceMpegReset(&mpv->ipu.mpeg);
            sfmpvp_SaveMpvp(player);
        }
    }
}

/* Writes len bytes of video data into the ring and gives back how many to count as taken. Without Sony's decoder it
   does nothing. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_Put
int SFMPVP_Put(void *sfd, char *src, int len) {
    SfdPly *player = sfd;
    SfdMpv *mpv;
    if (SFMPVP_IsSceMpegUsed(player) == 0) {
        return len;
    }
    mpv = player->trn[2].hn.mpv;
    return sfmpvp_PutVibuf(&mpv->ipu.stream, src, len);
}

/* Takes count bytes back off the ring. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_Unput
int SFMPVP_Unput(void *sfd, int count) {
    SfdPly *player = sfd;
    SfdMpv *mpv;
    if (SFMPVP_IsSceMpegUsed(player) == 0) {
        return count;
    }
    mpv = player->trn[2].hn.mpv;
    return viBufUnput(&mpv->ipu.stream, count);
}

/* Decodes one picture, with CRI's decoder or Sony's; -3 when Sony's had to be given an end code. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_DecodeFrmSj
int SFMPVP_DecodeFrmSj(MpvHn *hn, SfdSj *sj, SfdFrmPara *para, SfdPly *player) {
    SfdMpv *mpv;
    SfdIpuStream *stream;
    SfdIpuCtl *ipu;
    SfdMpvCond *cond;
    int result;
    int mbs;
    int mode;

    if (SFMPVP_IsSceMpegUsed(player) == 0) {
        return MPV_DecPicSj(hn, sj, para);
    }
    mpv = player->trn[2].hn.mpv;
    result = MPV_SkipFrmSj(hn, sj);
    stream = &mpv->ipu.stream;
    ipu = &mpv->ipu;
    cond = &mpv->cond;
    viBufRestartDMA(stream);
    viBufAddDMA(stream);
    mode = player->cre.bufFmt;
    ipu->endRequest = 1;
    mbs = (cond->max_width / 16) * (cond->max_height / 16);
    if (mode == 2) {
        sceMpegGetPicture(&mpv->ipu.mpeg, (unsigned int)para->dst, mbs);
    } else {
        sceMpegGetPictureRAW8(&mpv->ipu.mpeg, (unsigned int)para->dst, mbs);
    }
    ipu->endRequest = 0;
    viBufStopDMA(&ipu->stream);
    sfmpvp_ConsumePsc(player);
    return ipu->endSent ? -3 : result;
}

/* How many frames Sony's decoder has decoded. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_GetFrameCount
int SFMPVP_GetFrameCount(void *sfd) {
    SfdPly *player = sfd;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    return mpv->ipu.mpeg.frameCount;
}

/* Whether the ring holds enough pictures to decode one: three, or any number once the stream's end code has come.
   Always for CRI's decoder. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_IsPscEnough
int SFMPVP_IsPscEnough(void *sfd) {
    SfdPly *player = sfd;
    SfdMpv *mpv;
    SfdIpuCtl *ctl;
    if (SFMPVP_IsSceMpegUsed(player) == 0) {
        return 1;
    }
    mpv = player->trn[2].hn.mpv;
    ctl = &mpv->ipu;
    if (ctl->value == 1) {
        return 1;
    }
    if (ctl->pscCount < 3) {
        return 0;
    }
    return 1;
}

/* Counts one picture start code less in the ring. */
void sfmpvp_ConsumePsc(SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdIpuCtl *ipu = &mpv->ipu;

    ipu->pscCount--;
}

/* At the end of the input: lets the rest of the ring go out, and keeps whether an end code ended it. */
void SFMPVP_Flush(SfdPly *player, int endcode) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdIpuCtl *ipu = &mpv->ipu;

    viBufFlush(&ipu->stream);
    ipu->stopped = 1;
    ipu->value = endcode;
}

/* The decoder ran out of input: feeds the DMA queue, and once the end was requested and the queue is empty
   sends the sequence end code, once. */
// src: DW4 src/cri/sfmpvps2.c sfmpvps2_ExecIpu
int sfmpvps2_ExecIpu(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdIpuCtl *ctl = &mpv->ipu;
    SfdIpuStream *stream = &mpv->ipu.stream;

    viBufAddDMA(stream);
    if (ctl->endRequest != 0 && stream->queuedSct == 0) {
        ctl->endSent = 1;
        sfmpvp_PutVibuf(stream, D_00222598, 16);
        stream->restBytes = stream->bytes;
        viBufAddDMA(stream);
    }
    return 1;
}
