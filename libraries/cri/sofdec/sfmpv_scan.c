// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_scan.c */
/* CRI Sofdec video: decoder conditions, the ready and ended flags, joining streams, which pictures to skip, and
   handing frames out.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mpv_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

void sfmpv_SetFrmInf(SfdPly *player, SfdSlot *slot, SfdFrameInfo **out);
int sfmpv_IsPrepEnd(SfdPly *player);
void sfmpv_FixedStartTtu(SfdPly *player);
void sfmpv_SetTermDst(SfdPly *player, int value);
int sfmpv_CalcVideoTotTime(SfdPly *player);
int sfmpv_CalcAudioTotTime(SfdPly *player);
void sfmpv_GetDtime(SfdPly *player, int unused, int *first, int *second);
SfdVfrm *sfmpv_GetVfrmDataFromFrmInf(SfdPly *player, char *body);
SfdSlot *SFMPVF_SearchFrmObj(SfdPly *player, char *body);
int SFMPVF_IsTermDec(SfdPly *player);
int SFMPVF_GetNumFrm(SfdPly *player);
void SFMPVF_EndDrawFrm(SfdSlot *slot);
SfdSlot *SFMPVF_HoldFrm(SfdPly *player, int *out);

/* Sets a condition of the handle's video decoder, or of all new decoders when there is no handle. Condition 5 is
   always set to 0. */
// src: DW4 src/cri/sfmpv.c SFD_SetMpvCond
void SFD_SetMpvCond(void *sfd, int mode, int value) {
    SfdPly *player = sfd;
    void *h = 0;
    if (player != 0) {
        SfdMpv *mpv;
        if (SFLIB_CheckHn(player) != 0) {
            sfd_ReportError(0, 0xff000181);
            return;
        }
        mpv = player->trn[2].hn.mpv;
        h = mpv->handle;
    }
    if (MPV_SetCond(h, mode, mode != 5 ? value : 0) != 0) {
        sfd_ReportError(player, 0xff000f12);
        return;
    }
}

/* Sends the video's user data of one kind (index) to a stream joint, and calls fn when some went in. */
// src: DW4 src/cri/sfmpv.c SFD_SetVideoUsrSj
int SFD_SetVideoUsrSj(SfdPly *player, int index, SfdSj *sj, M2vUsrDatFn fn, void *obj) {
    SfdMpv *mpv;
    if (SFLIB_CheckHn(player) != 0) {
        return sfd_ReportError(0, 0xFF000184);
    }
    mpv = player->trn[2].hn.mpv;
    MPV_SetUsrSj(mpv->handle, index, sj, fn, obj);
    return 0;
}

/* Marks the video's output as ready once its input is and enough has been decoded. */
// src: DW4 src/cri/sfmpv.c sfmpv_ChkPrepFlg
void sfmpv_ChkPrepFlg(SfdPly *player) {
    SfdTrnSlot *streams = &player->trn[2];
    int target = streams->bufOut[0];
    int source = streams->bufIn;
    if (SFBUF_GetPrepFlg(player, target) != 1 && SFBUF_GetPrepFlg(player, source) == 1
        && sfmpv_IsPrepEnd(player) != 0) {
        SFBUF_SetPrepFlg(player, target, 1);
        sfmpv_FixedStartTtu(player);
    }
}

/* Whether enough frames are decoded to start: the number in condition 23, or all the handle's frames if that is -1 or
   larger. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsPrepFrmEnough
int sfmpv_IsPrepFrmEnough(SfdPly *player) {
    int need = player->cond[23];
    int nfrm = player->cre.nfrm;

    if (need == -1) {
        need = nfrm;
    }
    if (nfrm < need) {
        need = nfrm;
    }
    if (SFMPVF_GetNumFrm(player) < need) {
        return 0;
    }
    return 1;
}

/* Marks the video's output as ended once the last frame has been handed out. A movie without one decoded picture also
   loses its video condition. */
// src: DW4 src/cri/sfmpv.c sfmpv_ChkTermFlg
void sfmpv_ChkTermFlg(SfdPly *player) {
    SfdPlyInf *decode = &player->plyInf;
    int status = SFMPVF_GetNumFrm(player);
    if (status == -1 || (SFMPVF_IsTermDec(player) != 0 && status == 1 && decode->frmOut != 0)) {
        sfmpv_SetTermDst(player, 1);
        if (decode->numTotalDec == 0) {
            SFSET_SetCond(player, 5, 0);
        }
    }
}

/* Reports an error when the video input is so full that not even one sector fits any more. */
// src: DW4 src/cri/sfmpv.c sfmpv_CheckViBufSiz
int sfmpv_CheckViBufSiz(SfdPly *player) {
    int index = player->trn[2].bufIn;
    int total = SFBUF_GetRingBufSiz(player, index);
    if (total - SFBUF_RingGetDataSiz(player, index) < player->cre.unit) {
        return sfd_ReportError(player, 0xFF000F1C);
    }
    return 0;
}

/* The first piece of the video input, without taking it. */
// src: DW4 src/cri/sfmpv.c sfmpv_PeekChnk
void sfmpv_PeekChnk(SfdPly *player, SfdSjChunk *out) {
    SfdBufStat info;
    if (SFBUF_RingGetRead(player, player->trn[2].bufIn, &info) != 0) {
        out->data = 0;
        out->len = 0;
    } else {
        out->data = info.ck0.data;
        out->len = info.ck0.len;
    }
}

/* Adds the length of the stream that ended, by its audio or else by its video, to the time of the streams joined so
   far, and starts the times anew; -1 while the audio length is not known yet. */
// src: DW4 src/cri/sfmpv.c sfmpv_ConcatSub
int sfmpv_ConcatSub(SfdPly *player) {
    SfdTim *timer = &player->tim;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    int count;
    if (SFSET_GetCond(player, 6) == 0) {
        count = sfmpv_CalcVideoTotTime(player);
    } else {
        count = sfmpv_CalcAudioTotTime(player);
        if (count < 0) {
            return -1;
        }
    }
    if (count > 0) {
        SFCON_UpdateConcatTime(player, count);
        mpv->nconcat++;
        if (SFMPVP_IsSceMpegUsed(player) != 0) {
            timer->concat_frmcnt = SFMPVP_GetFrameCount(player) + 1;
        }
    }
    SFTIM_InitTtu(&timer->state, 0x7FFFFFFF);
    SFTIM_InitTtu(&timer->best, -1);
    mpv->dlmmask = 192;
    return 0;
}

/* Whether a picture of this type (1 I, 2 P, 3 B) depends on a picture that was skipped or lost: P and B in state 2, B
   in state 3. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsDefect
int sfmpv_IsDefect(SfdPly *player, int kind) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    unsigned int mode = mpv->picstat;
    int result = 0;
    switch (mode) {
    case 4: /* match: the empty case decides the order of the compares. */
        break;
    case 2:
        if ((unsigned int)(kind - 2) < 2) {
            result = 1;
        }
        break;
    case 3:
        result = kind == mode;
        break;
    }
    return result;
}

/* Whether pictures of this type are not to be decoded: conditions 2, 3 and 4 allow I, P and B pictures. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsPtypeSkip
int sfmpv_IsPtypeSkip(SfdPly *player, unsigned int kind) {
    int *cond = player->cond;
    int value;

    switch (kind) {
    case 1:
        value = cond[2];
        break;
    case 2:
        value = cond[3];
        break;
    case 3:
        value = cond[4];
        break;
    default:
        return 1;
    }
    return value == 0;
}

/* Whether the picture would be shown late: the timer's skip hook decides when one is set, otherwise
 * its display time against the current time, within the allowed number of skips. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsLate
int sfmpv_IsLate(SfdPly *player, unsigned int type) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdTim *timer = &player->tim;
    SfdTimeRec *cur = &timer->cur;
    SfdTimeRec *ofs = &timer->vofst;
    int time;
    int unit;
    int now;
    int nowUnit;
    int dnum;
    int dden;

    if (ofs->valid == 0) {
        time = 0;
    } else {
        time = cur->time - ofs->time + timer->tally.total;
    }
    unit = cur->unit;
    if (timer->isSkipFn != 0) {
        return timer->isSkipFn(player, type, time, unit);
    }
    if (type == 1) {
        SFTIM_UpdateItime(timer, time);
    }
    if (type == 1 || type == 2) {
        time = SFTIM_GetNextItime(timer, time);
    }
    if (SFTIM_GetSpeed(player) <= 1000 && mpv->nskip >= player->cond[38]) {
        return 0;
    }
    SFTIM_GetTime(player, &now, &nowUnit);
    if (now < 0) {
        return 0;
    }
    sfmpv_GetDtime(player, type, &dnum, &dden);
    time = time - unit * dnum / dden;
    if (UTY_CmpTime(now, nowUnit, time, unit) != 0) {
        return 0;
    }
    mpv->nskip++;
    return 1;
}

/* Hands out the next frame to show, or none, and makes its time the current one. */
// src: DW4 src/cri/sfmpv.c SFMPV_GetRead
int SFMPV_GetRead(SfdPly *player, SfdFrameInfo **out) {
    int buf[4];
    SfdTim *timer = &player->tim;
    SfdSlot *slot;
    if (SFMPVF_GetNumFrm(player) == -1) {
        *out = 0;
        return 0;
    }
    slot = SFMPVF_HoldFrm(player, buf);
    if (slot == 0) {
        *out = 0;
        return 0;
    }
    sfmpv_SetFrmInf(player, slot, out);
    timer->base = (*out)->time;
    timer->base_frames = (*out)->unit;
    return 0;
}

/* Takes back the frame that was handed out; anything but the current frame is an error. */
// src: DW4 src/cri/sfmpv.c sfmpv_AddReadSub
int sfmpv_AddReadSub(SfdPly *player, char *body) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdVfrm *record = sfmpv_GetVfrmDataFromFrmInf(player, body);
    SfdSlot *found;
    SfdSlot *current;
    if (record->used != 1) {
        return sfd_ReportError(player, 0xFF000F0E);
    }
    found = SFMPVF_SearchFrmObj(player, body);
    current = mpv->current;
    if (current != found) {
        return sfd_ReportError(player, 0xFF000F0F);
    }
    record->used = 0;
    SFMPVF_EndDrawFrm(current);
    return 0;
}

/* Holds a frame so that the decoder does not use its buffer again. */
// src: DW4 src/cri/sfmpv.c SFD_LockFrm
void SFD_LockFrm(SfdPly *player, char *body) {
    SfdSlot *slot;
    if (SFLIB_CheckHn(player) != 0) {
        sfd_ReportError(0, 0xFF000188);
        return;
    }
    slot = SFMPVF_SearchFrmObj(player, body);
    if (slot == 0) {
        sfd_ReportError(player, 0xFF000F30);
    } else {
        slot->refs++;
    }
    player->plyInf.lockCnt++;
}

/* Lets go of a frame held by SFD_LockFrm. */
// src: DW4 src/cri/sfmpv.c SFD_UnlockFrm
void SFD_UnlockFrm(SfdPly *player, char *body) {
    SfdSlot *slot;
    int count;
    if (SFLIB_CheckHn(player) != 0) {
        sfd_ReportError(0, 0xFF000189);
    } else {
        slot = SFMPVF_SearchFrmObj(player, body);
        if (slot == 0) {
            sfd_ReportError(player, 0xFF000F31);
        } else {
            count = slot->refs - 1;
            slot->refs = count < 0 ? 0 : count;
        }
        player->plyInf.lockCnt--;
    }
}

/* The frame record that holds this frame information. */
SfdVfrm *sfmpv_GetVfrmDataFromFrmInf(SfdPly *player, char *body) {
    return (SfdVfrm *)(body - 4);
}

/* Whether a B picture changes nothing and can be skipped, unless condition 7 forbids it. Such pictures are
   counted. */
int sfmpv_IsEmptyBpic(SfdPly *player, int type, SfdSjChunk *chunk) {
    SfdMvInf *inf;
    SfdPlyInf *plyInf;
    int empty;

    if (type != 3) {
        return 0;
    }
    if (SFSET_GetCond(player, 7) != 0) {
        return 0;
    }
    inf = &player->mvInf;
    plyInf = &player->plyInf;
    empty = MPV_IsEmptyBpic((unsigned char *)chunk->data, chunk->len, inf->mbWidth * inf->mbHeight);
    if (empty != 0) {
        plyInf->numSkipEmptyB++;
    }
    return empty;
}

#ifdef NON_MATCHING /* 17 words: the last seven picture members are loaded and stored in another order */
/* Fills the frame information handed to the application from the decoded frame and marks it as handed out. */
void sfmpv_SetFrmInf(SfdPly *player, SfdSlot *slot, SfdFrameInfo **out) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    M2vPicAtr *pic = &slot->info;
    SfdVfrm *record;

    record = SFMPVF_SearchVfrmData(player, slot);
    *out = &record->inf;
    record->used = 1;
    mpv->current = slot;
    (*out)->width = pic->horizontal_size;
    (*out)->height = pic->vertical_size;
    (*out)->x_mb = pic->mb_width;
    (*out)->y_mb = pic->mb_height;
    (*out)->picType = pic->picture_coding_type;
    (*out)->time = slot->ftime;
    (*out)->unit = slot->tunit;
    (*out)->bufFmt = player->cre.bufFmt;
    (*out)->buf = slot->buf;
    (*out)->errcnt = slot->errcnt;
    (*out)->rcvcnt = slot->rcvcnt;
    (*out)->concat_cnt = slot->concat_cnt;
    (*out)->time_per_file = slot->time_per_file;
    (*out)->cat_time = slot->cat_time;
    (*out)->picUsr = slot->blob;
    (*out)->picture_structure = pic->picture_structure;
    (*out)->chroma_format = pic->chroma_format;
    (*out)->progressive_frame = pic->progressive_frame;
    (*out)->top_field_first = pic->top_field_first;
    (*out)->repeat_first_field = pic->repeat_first_field;
    (*out)->rsv[0] = pic->rsv[0];
    (*out)->rsv[1] = pic->rsv[1];
}
#endif
