// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_scan5.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mwply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/sfdply.h"
#include "cri/mpv.h"
#include "cri/string_2.h"
#include "cri/mps.h"
#include "cri/uty.h"
#include "cri/stddef_2.h"
#include "cri/sfd.h"

extern SfdMpvCond sfmpv_para;

extern SfdMpvWorkBufs sfmpv_rfb_adr_tbl;

extern SfdMpvFrameBufs sfmpv_ta_adr_tbl;

int sfmpv_Nfrm2Pts(int count, int rate);

int sfmpv_DetectTcErr(SfdPly *player, M2vPicAtr *pic);

void sfmpv_DoReformTc(SfdPly *player, M2vPicAtr *pic, long long id, int flag);

int sfmpv_DestroySub(void *handle);

void sfmpv_ReformTc(SfdPly *player, M2vPicAtr *pic, long long a, int b);

int sfmpv_fps_round[10] = {
    0, 24, 24, 25, 30, 30, 50, 60, 60, 0,
};

int sfmpv_conv_29_97[8] = {
    107891, 17981, 1800, 1798, 28, 30, 10, 2,
};

int sfmpv_conv_59_94[8] = {
    215783, 35963, 3600, 3596, 56, 60, 10, 4,
};

/* Outbreak's: a 32-bit time, through UTY_MulDiv */
// src: DW4 src/cri/sfmpv.c sfmpv_Nfrm2Pts
int sfmpv_Nfrm2Pts(int count, int rate)  {
    return UTY_MulDiv(count, 22500000, rate);
}

// src: DW4 src/cri/sfmpv.c sfmpv_ReformTc
void sfmpv_ReformTc(SfdPly *player, M2vPicAtr *pic, long long a, int b)  {
    int enabled = SFSET_GetCond(player, 52);
    if (enabled == 0) {
        if (a >= 0 || pic->gsc_count == 0 /* Outbreak's doesn't test repeat_first_field */
            || (b != 0 && sfmpv_DetectTcErr(player, pic) != 0)) {
            enabled = 1;
            SFSET_SetCond(player, 52, 1);
        }
    }
    if (enabled == 1) {
        sfmpv_DoReformTc(player, pic, a, b);
    }
}

int sfmpv_DetectTcErr(SfdPly *player, M2vPicAtr *pic);

void sfmpv_DoReformTc(SfdPly *player, M2vPicAtr *pic, long long id, int flag);

// src: DW4 src/cri/sfmpv.c SFMPV_Destroy
extern int sfmpv_fps_round[];
void Sofdec_repack_seven_video_timecode_metadata_words_candidate(int *src, int *dst);
/* match: unprototyped, so sfmpv_DoReformTc passes its 64-bit PTS whole; sfmpv_Pts2Tc takes an int */
void sfmpv_Pts2Tc();
int UTY_MulDivRound(int a, int b, int c);
extern int SFTIM_prate[];
extern int sfmpv_conv_29_97[], sfmpv_conv_59_94[];
void sfmpv_NextTc(SfdTimeCode *src, int rate, int drop, SfdTimeCode *dst);

/* Whether pic's time code is not within condition 53's seconds after the last decoded frame's. */
int sfmpv_DetectTcErr(SfdPly *player, M2vPicAtr *pic) {
    SfdTimeCode tc;
    int now;
    int rate;
    int start;
    int span;

    if (player->tim.best.valid == 0) {
        return 0;
    }
    Sofdec_repack_seven_video_timecode_metadata_words_candidate((int *)pic, (int *)&tc);
    SFTIM_Tc2Time(&tc, &now, &rate);
    SFTIM_Tc2Time(&player->tim.best.tc, &start, &rate);
    span = SFSET_GetCond(player, 53) * rate;
    if (now <= start) {
        return 1;
    }
    if (now < start + span) {
        return 0;
    }
    return 1;
}

/* Replaces pic's time code: from the PTS when asked and present, else the one after the last decoded frame's, or
   that one with the temporal reference unwrapped; zeroed with nothing decoded and no seek record. */
void sfmpv_DoReformTc(SfdPly *player, M2vPicAtr *pic, long long pts, int flag) {
    int rate = pic->frame_rate_code;
    int tmpref = pic->temporal_reference;
    int drop = pic->drop_frame_flag;
    SfdTimeCode *last = &player->tim.best.tc;
    int *valid = &player->tim.best.valid;
    SfdTimeCode tc;

    if (flag != 0 && pts >= 0) {
        sfmpv_Pts2Tc(pts, rate, drop, tmpref, &tc);
        pic->time_code_hours = tc.hour;
        pic->time_code_minutes = tc.minute;
        pic->time_code_seconds = tc.second;
        pic->time_code_pictures = tc.frame;
    } else if (*valid == 0) {
        if (player->see.rec == 0) {
            pic->drop_frame_flag = 0;
            pic->time_code_hours = 0;
            pic->time_code_minutes = 0;
            pic->time_code_seconds = 0;
            pic->time_code_pictures = 0;
        }
    } else if (flag != 0) {
        sfmpv_NextTc(last, rate, drop, &tc);
        pic->time_code_hours = tc.hour;
        pic->time_code_minutes = tc.minute;
        pic->time_code_seconds = tc.second;
        pic->time_code_pictures = tc.frame;
    } else {
        pic->time_code_hours = last->hour;
        pic->time_code_minutes = last->minute;
        pic->time_code_seconds = last->second;
        pic->time_code_pictures = last->frame;
        pic->temporal_reference = tmpref + (last->add - tmpref + 0x337) / 1024 * 1024;
    }
}

/* The time code of the time pts (in 1/22500000 s) less tmpref frames, at frame rate `prate`; drop-frame codes at
   29.97 and 59.94 use the tables of frames per hour, ten minutes and minute. */
void sfmpv_Pts2Tc(int pts, int prate, int drop, int tmpref, SfdTimeCode *tc) {
    int rate = SFTIM_prate[prate];
    int rnd = sfmpv_fps_round[prate];
    int *tbl;
    int fno;
    int hour;
    int ten;
    int min;
    int sec;
    int frm;
    int sec_tot;
    int min_tot;

    fno = UTY_MulDivRound(pts, rate, 22500000) - tmpref;
    fno = (fno < 0) ? 0 : fno;
    if (drop != 0 && (rate == 29970 || rate == 59940)) {
        tbl = (rate == 29970) ? sfmpv_conv_29_97 : sfmpv_conv_59_94;
        hour = fno / tbl[0];
        fno = fno % tbl[0];
        ten = fno / tbl[1];
        fno = fno % tbl[1];
        if (fno < tbl[2]) {
            min = 0;
            sec = fno / tbl[5];
            frm = fno % tbl[5];
        } else {
            fno -= tbl[2];
            min = fno / tbl[3] + 1;
            fno = fno % tbl[3];
            if (fno < tbl[4]) {
                sec = 0;
                frm = fno + tbl[7];
            } else {
                fno -= tbl[4];
                sec = fno / tbl[5] + 1;
                frm = fno % tbl[5];
            }
        }
        min += tbl[6] * ten;
    } else {
        sec_tot = fno / rnd;
        frm = fno % rnd;
        min_tot = sec_tot / 60;
        sec = sec_tot % 60;
        hour = min_tot / 60;
        min = min_tot % 60;
    }
    tc->hour = hour;
    tc->minute = min;
    tc->second = sec;
    tc->frame = frm;
}

/* The time code of the frame after src, at frame rate `rate`; drop-frame codes skip frames 0 and 1 of a minute. */
void sfmpv_NextTc(SfdTimeCode *src, int rate, int drop, SfdTimeCode *dst) {
    int round;
    int frame;
    int hour;
    int minute;
    int second;

    round = sfmpv_fps_round[rate];
    frame = src->frame + src->add + 1;
    hour = src->hour;
    minute = src->minute;
    second = src->second;
    second += frame / round;
    frame %= round;
    minute += second / 60;
    second %= 60;
    hour += minute / 60;
    minute %= 60;
    if (drop != 0 && second == 0 && minute % 10 != 0 && (frame == 0 || frame == 1)) {
        frame = 2;
    }
    dst->hour = hour;
    dst->minute = minute;
    dst->second = second;
    dst->frame = frame;
}

/* Records the first picture's time code (its temporal reference left out) as the stream's start, once. */
/* likely: sfmpv_SetHeadTtu (high; DW4's body, taking the time code from Sofdec_repack_seven_video_timecode_metadata_words_candidate) */
void Sofdec_latch_first_video_timecode_baseline_with_zero_reference_candidate(SfdPly *player, M2vPicAtr *pic) {
    SfdTimeRec *state = &player->tim.state;
    SfdTimeCode tc;
    int time;
    int unit;

    if (state->valid != 0) {
        return;
    }
    Sofdec_repack_seven_video_timecode_metadata_words_candidate((int *)pic, (int *)&tc);
    tc.add = 0;
    SFTIM_Tc2Time(&tc, &time, &unit);
    state->tc = tc;
    state->time = time;
    state->unit = unit;
    state->valid = 1;
}

/* Records the decoded picture's time since the stream's start, and keeps the latest one. */
/* likely: sfmpv_SetDecTtu (high; DW4's body, taking the time code from Sofdec_repack_seven_video_timecode_metadata_words_candidate) */
void Sofdec_publish_relative_video_timecode_and_non_decreasing_latest_record_candidate(SfdPly *player, M2vPicAtr *pic) {
    SfdTimeRec *state = &player->tim.state;
    SfdTimeRec *cur = &player->tim.cur;
    SfdTimeRec *best = &player->tim.best;
    SfdTimeCode tc;
    int time;
    int unit;

    Sofdec_repack_seven_video_timecode_metadata_words_candidate((int *)pic, (int *)&tc);
    SFTIM_Tc2Time(&tc, &time, &unit);
    cur->tc = tc;
    cur->time = time - state->time;
    cur->valid = 1;
    cur->unit = unit;
    if (cur->time >= best->time) {
        *best = *cur;
    }
}

int SFMPV_Destroy(SfdPly *player)  {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    void *dec = mpv->handle;
    if (dec == 0)
        return 0;
    sfmpv_para = mpv->cond;
    sfmpv_rfb_adr_tbl = mpv->work;
    sfmpv_ta_adr_tbl = mpv->bufs; /* Outbreak's keeps no picture user buffer */
    SFMPVP_Destroy(player);
    if (sfmpv_DestroySub(dec) != 0)
        return sfd_ReportError(player, 0xFF000F0C);
    mpv->handle = 0;
    return 0;
}

int sfmpv_DestroySub(void *handle);

void Sofdec_repack_seven_video_timecode_metadata_words_candidate(int *src, int *dst) {
    dst[0] = src[4];
    dst[1] = src[7];
    dst[2] = src[8];
    dst[3] = src[9];
    dst[4] = src[10];
    dst[5] = src[11];
    dst[6] = src[5];
}

int sfmpv_IsDefect(SfdPly *player, int kind);
int sfmpv_IsPtypeSkip(SfdPly *player, unsigned int kind);

/* Records the start offset of the video: the time code of the current picture less the stream's start time. */
/* likely: sfmpv_SetStartTtu (medium; God Hand's body of that name does the same with other types) */
void Sofdec_latch_first_published_picture_baseline_with_B_reference_policy_candidate(SfdPly *player) {
    SfdTimeRec *rec = &player->tim.vofst;
    SfdTimeRec *start = &player->tim.state;

    if (rec->valid == 0) {
        SfdTimeCode tc = player->tim.cur.tc;
        int time;
        int unit;
        int t;
        int u;

        if (sfmpv_IsDefect(player, 3) == 0) {
            if (sfmpv_IsPtypeSkip(player, 3) == 0) {
                tc.add = 0;
            }
        }
        SFTIM_Tc2Time(&tc, &time, &unit);
        rec->tc = tc;
        /* match: volatile reads and stores keep unit loaded ahead of time and valid stored ahead of the difference */
        u = *(volatile int *)&unit;
        t = *(volatile int *)&time - *(volatile int *)&start->time;
        *(volatile int *)&rec->valid = 1;
        *(volatile int *)&rec->time = t;
        rec->unit = u;
    }
}
