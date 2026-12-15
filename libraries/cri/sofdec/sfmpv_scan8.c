// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_scan8.c */
/* CRI Sofdec video: its ended flags, the decoder's status and the time stamps.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c. */
#ifndef VERSION_F2
#define SFBUF_GetTermFlg func_00167A40
#endif
#define sfmpv_SetFrmPicUsr Sofdec_preserve_reference_userdata_and_select_B_picture_userdata_candidate
#define sfmpv_SetFrmTime Sofdec_publish_picture_timestamp_and_track_latest_movie_position_candidate
#define SFMPVF_AllocFrm Sofdec_reserve_first_idle_unreferenced_picture_descriptor_candidate
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mpv_ob.h" /* Outbreak's layout */
#include "cri/uty.h"
#include "cri/string_2.h"

int sfmpv_ComplementPts(SfdTim *timer, SfdPtsComp *comp, M2vPicAtr *pic, SfdItem *entry, int newGop);
int sfmpv_Nfrm2Pts(int n, int rate);
void sfmpv_PeekPicUsr(SfdSj *source, int *kind, char **data, int *size);
void sfmpv_CopyPicUsr(SfdSjChunk *dst, SfdSjChunk *src);
void SFLIB_LockCs(void *guard);
void SFLIB_UnlockCs(void *guard);

/* Whether the video's output is marked as ended. */
// src: DW4 src/cri/sfmpv.c sfmpv_GetTermDst
int sfmpv_GetTermDst(SfdPly *player) {
    return SFBUF_GetTermFlg(player, player->trn[2].bufOut[0]);
}

/* Whether the video's input is marked as ended. */
// src: DW4 src/cri/sfmpv.c sfmpv_GetTermSrc
int sfmpv_GetTermSrc(SfdPly *player) {
    return SFBUF_GetTermFlg(player, player->trn[2].bufIn);
}

/* Reports the decoder's status: 0 is fine, -2 and -3 only when nothing was read, anything else as `code`. */
int sfmpv_ChkMpvErr(SfdPly *player, unsigned int status, int n, int code) {
    switch (status) {
    case 0:
        return 0;
    case 0xFFFFFFFE:
        if (n > 0) {
            return 0;
        }
        return sfd_ReportError(player, status);
    case 0xFFFFFFFD:
        if (n > 0) {
            return 0;
        }
        return sfd_ReportError(player, status);
    default:
        return sfd_ReportError(player, code);
    }
}

/* The picture's time from the time stamp queued at its picture header, or -1. */
void sfmpv_ReadPtsQue(SfdPly *player, M2vPicAtr *pic, SfdSjChunk *chunk, int *time, int newGop) {
    SfdTrnSlot *slot = &player->trn[2];
    SfdMpv *mpv;
    int index;
    char *pos;
    SfdItem entry;

    mpv = slot->hn.mpv;
    index = slot->bufIn;
    *time = -1;
    pos = MPV_SearchDelim(chunk->data, chunk->len, 4);
    if (pos == 0) {
        return;
    }
    SFPTS_ReadPtsQue(player, index, (unsigned int)pos, &entry);
    if (entry.pos < 0) {
        return;
    }
    *time = sfmpv_ComplementPts(&player->tim, &mpv->ptscomp, pic, &entry, newGop);
}

/* Clears the last time stamp, from which missing ones are worked out. */
// src: DW4 src/cri/sfmpv.c sfmpv_InitComplementPts
void sfmpv_InitComplementPts(SfdPtsComp *comp) {
    SfdItem *ent = &comp->ptsent;
    comp->tmpref = 0;
    comp->ofst = 0;
    comp->max = 0;
    ent->pos = -1;
    ent->addr = 0;
    ent->size = -1;
}

/* The picture's time stamp: the queued PTS counted from the stream's first, or, for pictures sharing a PTS
   entry, that plus the frames since the picture that carried it. */
// src: DW4 src/cri/sfmpv.c sfmpv_ComplementPts
int sfmpv_ComplementPts(SfdTim *timer, SfdPtsComp *comp, M2vPicAtr *pic, SfdItem *entry, int newGop) {
    int rate = SFTIM_prate[pic->frame_rate_code];
    int number = pic->temporal_reference;
    int origin;
    int time;
    int distance;

    if (timer->baseTime < 0) {
        origin = entry->pos - sfmpv_Nfrm2Pts(number, rate);
        if (origin < 0) {
            origin = 0;
        }
        timer->baseTime = origin;
    }
    time = entry->pos - timer->baseTime;
    if (time < 0) {
        time = 0;
    }
    if (memcmp(&comp->ptsent, entry, 4) != 0) {
        int type = pic->picture_coding_type;

        comp->ptsent = *entry;
        comp->tmpref = number;
        comp->ofst = 0;
        if (type == 3) {
            comp->max = 1;
        } else {
            comp->max = 0;
        }
    } else {
        if (newGop) {
            comp->ofst += comp->max + 1;
            comp->max = 0;
            comp->tmpref = 0;
        }
        distance = number - comp->tmpref;
        comp->max = (comp->max > distance) ? comp->max : distance;
        time += sfmpv_Nfrm2Pts(comp->ofst + distance, rate);
        if (time < 0) {
            time = 0;
        }
    }
    return time;
}

/* Keeps the picture user data a reference picture carried, and gives a B picture the user data that came with
   the stream. */
// src: DW4 src/cri/sfmpv.c sfmpv_SetFrmPicUsr
void sfmpv_SetFrmPicUsr(SfdPly *player, SfdSlot *slot, void *source) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    int kind;
    char *data;
    int size;
    if ((unsigned int)(slot->info.picture_coding_type - 1) < 2) {
        sfmpv_CopyPicUsr(&mpv->pool.slot[1], slot->blob);
    }
    sfmpv_PeekPicUsr(source, &kind, &data, &size);
    if (kind == 3) {
        memcpy(slot->blob->data, data, size);
        slot->blob->len = size;
    } else {
        sfmpv_CopyPicUsr(slot->blob, &mpv->pool.slot[1]);
    }
}

/* Stamps a decoded picture's display time from the movie's current time record (the DW4 code takes the picture's own
   record) and moves the furthest decoded time on. */
// src: DW4 src/cri/sfmpv.c sfmpv_SetFrmTime
void sfmpv_SetFrmTime(SfdPly *player, SfdSlot *slot) {
    SfdTim *timer = &player->tim;
    SfdTimeRec *in = &timer->cur;
    int t;
    int rate;
    slot->tunit = in->unit;
    slot->ftime = in->time - player->tim.vofst.time + timer->tally.total;
    slot->time_per_file = in->time;
    slot->cat_time = in->time + timer->tally.total;
    if (SFMPVP_IsSceMpegUsed(player) != 0) {
        rate = SFTIM_prate[slot->info.frame_rate_code];
        t = UTY_MulDiv(in->unit, (SFMPVP_GetFrameCount(player) - timer->concat_frmcnt) * 1000, rate);
        slot->time_per_file = t;
        slot->ftime = slot->cat_time = t + timer->tally.total;
    }
    if (timer->dec_time < slot->ftime) {
        timer->dec_time = slot->ftime;
        timer->dec_unit = slot->tunit;
    }
}

/* Takes the first picture slot nobody uses or refers to, and marks it in use; null when there is none. */
// src: DW4 src/cri/sfmpv.c SFMPVF_AllocFrm
SfdSlot *SFMPVF_AllocFrm(SfdPly *player) {
    char guard[16];
    SfdMpv *mpv;
    SfdSlot *slot;
    int i;
    int n;
    SFLIB_LockCs(guard);
    mpv = player->trn[2].hn.mpv;
    n = mpv->slotCount;
    slot = mpv->slots;
    for (i = 0; i < n; i++, slot++) {
        if (slot->state == 0 && slot->refs == 0) {
            slot->state = 1;
            break;
        }
    }
    if (i == n) {
        slot = 0;
    }
    SFLIB_UnlockCs(guard);
    return slot;
}
