// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sftim.c */
/* CRI Sofdec clock (SFTIM): the movie's time, time codes, frame rates and the time statistics (SFTMR).
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

typedef void (*SfdTcFn)(int rate, SfdTimeCode *tc, int *time, int *unit);

int sftim_IsAudioStagnant(SfdPly *hn);
int sfdtim_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit);
int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit);
void sftim_UpdateTime(SfdPly *hn);
void sftim_Tc2TimeN(unsigned int rate, SfdTimeCode *tc, int *ticks, int *out_rate);
void sftim_AddHnVbIn(SfdPly *hn, int pos, int rate);
void sftim_AddExtClock(SfdPly *hn, int pos, int rate);

void convert_movie_timecode_with_24_base_minute_correction_candidate(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);
void convert_movie_timecode_with_30_base_minute_correction_candidate(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);
void convert_movie_timecode_with_60_base_minute_correction_candidate(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);
void sftim_Tc2Time23N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);
void sftim_Tc2Time29N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);
void sftim_Tc2Time59N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);

SfdTcFn sftim_tc2time[9][2] = {
    { 0, 0 },
    {
        (void (*)(int rate, SfdTimeCode *tc, int *time, int *unit))sftim_Tc2Time23N,
        (void (*)(int rate, SfdTimeCode *tc, int *time, int *unit))convert_movie_timecode_with_24_base_minute_correction_candidate,
    },
    {
        (void (*)(int rate, SfdTimeCode *tc, int *time, int *unit))sftim_Tc2TimeN,
        (void (*)(int rate, SfdTimeCode *tc, int *time, int *unit))sftim_Tc2TimeN,
    },
    {
        (void (*)(int rate, SfdTimeCode *tc, int *time, int *unit))sftim_Tc2TimeN,
        (void (*)(int rate, SfdTimeCode *tc, int *time, int *unit))sftim_Tc2TimeN,
    },
    {
        (void (*)(int rate, SfdTimeCode *tc, int *time, int *unit))sftim_Tc2Time29N,
        (void (*)(int rate, SfdTimeCode *tc, int *time, int *unit))convert_movie_timecode_with_30_base_minute_correction_candidate,
    },
    {
        (void (*)(int rate, SfdTimeCode *tc, int *time, int *unit))sftim_Tc2TimeN,
        (void (*)(int rate, SfdTimeCode *tc, int *time, int *unit))sftim_Tc2TimeN,
    },
    {
        (void (*)(int rate, SfdTimeCode *tc, int *time, int *unit))sftim_Tc2TimeN,
        (void (*)(int rate, SfdTimeCode *tc, int *time, int *unit))sftim_Tc2TimeN,
    },
    {
        (void (*)(int rate, SfdTimeCode *tc, int *time, int *unit))sftim_Tc2Time59N,
        (void (*)(int rate, SfdTimeCode *tc, int *time, int *unit))convert_movie_timecode_with_60_base_minute_correction_candidate,
    },
    {
        (void (*)(int rate, SfdTimeCode *tc, int *time, int *unit))sftim_Tc2TimeN,
        (void (*)(int rate, SfdTimeCode *tc, int *time, int *unit))sftim_Tc2TimeN,
    },
};

int SFTIM_prate[10] = {
    1, 23976, 24000, 25000, 29970, 30000, 50000, 59940, 60000, 0,
};

/* Sets up the clock part of the library; vrate is how many vertical blanks there are in 1000 seconds. */
// src: DW4 src/cri/sftim.c SFTIM_Init
void SFTIM_Init(SfdTimLib *lib, int vrate) {
    do {
    } while (0); /* match: an empty block, the remains of a macro; without it the stores come in another order. */
    lib->vcount = 0;
    lib->rsv = 0;
    lib->vrate = vrate;
}

/* Closes the clock part of the library: nothing to do. */
// src: DW4 src/cri/sftim.c SFTIM_Finish
void SFTIM_Finish(SfdTimLib *lib) {
}

/* Whether the sound has stood still for too long, which is also reported as an error. */
// src: DW4 src/cri/sftim.c SFTIM_IsStagnant
int SFTIM_IsStagnant(void *sfd) {
    SfdPly *hn = sfd;
    if (sftim_IsAudioStagnant(hn) != 0) {
        sfd_ReportError(hn, 0xFF000222);
        return 1;
    }
    return 0;
}

/* The movie's time, counted from its start. */
// src: DW4 src/cri/sftim.c SFD_GetTime
int SFD_GetTime(void *sfd, int *time, int *unit) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000121);
    }
    return SFTIM_GetTimeSub(hn, time, unit);
}

/* The movie's time, counted from where playing started. */
// src: DW4 src/cri/sftim.c SFD_GetTimeAfterSeek
int SFD_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit) {
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000127);
    }
    return sfdtim_GetTimeAfterSeek(hn, time, unit);
}

/* The time, counted from where playing started. */
// src: DW4 src/cri/sftim.c sfdtim_GetTimeAfterSeek
int sfdtim_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit) {
    return SFTIM_GetTime(hn, time, unit);
}

/* The time read from the clock now, not the one kept at the last server call. */
// src: DW4 src/cri/sftim.c SFD_GetNowTime
int SFD_GetNowTime(SfdPly *hn, int *time, int *unit) {
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000128);
    }
    return SFTIM_GetNowTime(hn, time, unit);
}

/* The time without a clock: -2 while the movie plays. */
// src: DW4 src/cri/sftim.c sftim_GetTimeNone
int sftim_GetTimeNone(void *sfd, int *time, int *unit) {
    SfdPly *hn = sfd;

    if (SFTIM_ChkRegularTime(hn, time, unit) == 0) {
        return 0;
    }
    *time = -2;
    *unit = 1;
    return 0;
}

/* The time when the user's frames are the clock: -1 when the movie is not playing; while it plays, nothing is set. */
// src: DW4 src/cri/sftim.c sftim_GetTimeUfrm
int sftim_GetTimeUfrm(void *sfd, int *time, int *unit) {
    SFTIM_ChkRegularTime(sfd, time, unit);
    return 0;
}

/* Whether the movie is in a state that has a time (4, playing, or 6, or their negatives); if not, the time is set to
   -1. */
// src: DW4 src/cri/sftim.c SFTIM_ChkRegularTime
int SFTIM_ChkRegularTime(void *sfd, int *time, int *unit) {
    SfdPly *hn = sfd;
    int state = hn->stat;
    if ((state != 4) && (state != -4) && (state != 6) && (state != -6)) {
        *time = -1;
        *unit = 1;
        return 0;
    }
    return 1;
}

/* Compares two times with different units. */
// src: DW4 src/cri/sftim.c SFD_CmpTime
int SFD_CmpTime(int num0, int den0, int num1, int den1) {
    return UTY_CmpTime(num0, den0, num1, den1);
}

/* Reads the clock anew, unless condition 71 leaves that to the library. */
// src: DW4 src/cri/sftim.c sftim_UpdateTimeHn
int SFD_UpdateTime(void *sfd) {
    SfdPly *hn = sfd;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF00012A);
    }
    if (SFSET_GetCond(hn, 71) == 1) {
        return 0;
    }
    sftim_UpdateTime(hn);
    return 0;
}

/* Turns a time code into a time, by the function for its frame rate and drop-frame flag. */
// src: DW4 src/cri/sftim.c SFTIM_Tc2Time
void SFTIM_Tc2Time(SfdTimeCode *tc, int *time, int *unit) {
    int type = tc->rate;
    int context = SFTIM_prate[type];
    SfdTcFn handler = sftim_tc2time[type][tc->drop];
    if (handler == 0) {
        sfd_ReportError(0, 0xFF000221);
        *time = 0;
        *unit = 1;
        return;
    }
    handler(context, tc, time, unit);
}

/* Turns a time code at 23.976 frames a second, without dropped frame numbers, into a time in 1/1000 frames (it counts
   24 a second). */
// src: DW4 src/cri/sftim.c sftim_Tc2Time23N
void sftim_Tc2Time23N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate) {
    sftim_Tc2TimeN(24000, tc, ticks, out_rate);
    *out_rate = rate;
}

/* The same at 29.97 frames a second, counted as 30. */
// src: DW4 src/cri/sftim.c sftim_Tc2Time29N
void sftim_Tc2Time29N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate) {
    sftim_Tc2TimeN(30000, tc, ticks, out_rate);
    *out_rate = rate;
}

/* The same at 59.94 frames a second, counted as 60. */
// src: DW4 src/cri/sftim.c sftim_Tc2Time59N
void sftim_Tc2Time59N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate) {
    sftim_Tc2TimeN(60000, tc, ticks, out_rate);
    *out_rate = rate;
}

/* Turns a drop-frame time code at 23.976 frames a second into a time in 1/1000 frames.
   likely: sftim_Tc2Time23D (high; DW4's constants and shape, without its field term) */
void convert_movie_timecode_with_24_base_minute_correction_candidate(int rate, SfdTimeCode *tc, int *ticks,
                                                                     int *out_rate) {
    int minute, fromSeconds, fromHoursMinutes, frames;

    minute = tc->minute;
    fromHoursMinutes = tc->hour * 86292 + minute * 1438;
    frames = tc->frame + tc->add;
    fromSeconds = (tc->second * 12 + minute / 10) * 2;
    *ticks = (fromSeconds + fromHoursMinutes + frames) * 1000;
    *out_rate = rate;
}

/* The same at 29.97 frames a second.
   likely: sftim_Tc2Time29D (high; DW4's constants and shape, without its field term) */
void convert_movie_timecode_with_30_base_minute_correction_candidate(int rate, SfdTimeCode *tc, int *ticks,
                                                                     int *out_rate) {
    int minute, fromSeconds, fromHoursMinutes, frames;

    minute = tc->minute;
    fromHoursMinutes = tc->hour * 107892 + minute * 1798;
    frames = tc->frame + tc->add;
    fromSeconds = (tc->second * 15 + minute / 10) * 2;
    *ticks = (fromSeconds + fromHoursMinutes + frames) * 1000;
    *out_rate = rate;
}

/* The same at 59.94 frames a second.
   likely: sftim_Tc2Time59D (high; DW4's constants and shape, without its field term) */
void convert_movie_timecode_with_60_base_minute_correction_candidate(int rate, SfdTimeCode *tc, int *ticks,
                                                                     int *out_rate) {
    /* match: some other orders of these declarations swap registers. */
    int frames = tc->frame + tc->add;
    int hour = tc->hour;
    int second = tc->second;
    int minute = tc->minute;
    int fromSeconds = (second * 30 + minute / 10) * 2;
    int fromHoursMinutes = hour * 215892 + minute * 3598;

    *ticks = (fromSeconds + fromHoursMinutes + frames) * 1000;
    *out_rate = rate;
}

/* Moves the clocks one frame on when a paused movie is stepped by a frame (kind 2). */
// src: DW4 src/cri/sftim.c SFTIM_Pause
void SFTIM_Pause(void *sfd, unsigned int kind) {
    SfdPly *hn = sfd;
    int pos;
    int rate;
    switch (kind) {
    case 0:
    case 1:
        break;
    case 2:
        SFTIM_GetTimeOneFrmVideo(hn, &pos, &rate);
        sftim_AddHnVbIn(hn, pos, rate);
        sftim_AddExtClock(hn, pos, rate);
        break;
    }
}

/* The length of one frame as a time, 0 while the frame rate is not known. */
// src: DW4 src/cri/sftim.c SFTIM_GetTimeOneFrmVideo
void SFTIM_GetTimeOneFrmVideo(void *sfd, int *scale, int *rate) {
    SfdPly *hn = sfd;
    int index = hn->mvInf.frameRate;
    int value;
    if (index == 0) {
        *scale = 0;
        *rate = 29970;
        return;
    }
    value = SFTIM_prate[index];
    *scale = 1000;
    *rate = value;
}

/* The movie's frame rate in frames per 1000 seconds, -1 while it is not known. */
// src: DW4 src/cri/sftim.c SFD_GetFps
int SFD_GetFps(void *sfd, int *rate) {
    SfdPly *hn = sfd;
    int index;
    *rate = -1;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF00011B);
    }
    index = hn->mvInf.frameRate;
    if (index != 0) {
        *rate = SFTIM_prate[index];
    }
    return 0;
}

/* Whether the time to take this frame has come. */
// src: DW4 src/cri/sftim.c SFTIM_IsGetFrmTime
int SFTIM_IsGetFrmTime(void *sfd, SfdFrameInfo *frm) {
    SfdPly *hn = sfd;
    if (frm == 0) {
        return 0;
    }
    return SFTIM_IsGetFrmTimeTunit(hn, frm->time, frm->unit);
}

/* Clears a time statistic. */
// src: DW4 src/cri/sftim.c SFTMR_InitTsum
void SFTMR_InitTsum(SfdTsum *tsum) {
    SfdTsum *stat = tsum;
    stat->sum = 0;
    stat->min = 0x7FFFFFFFFFFFFFFFL;
    stat->max = 0;
    stat->count = 0;
}

/* Adds one measured time to a statistic: the sum, the shortest, the longest and the count. */
// src: DW4 src/cri/sftim.c SFTMR_AddTsum
void SFTMR_AddTsum(SfdTsum *tsum, long time) {
    SfdTsum *stat = tsum;
    stat->sum += time;
    stat->min = (time < stat->min) ? time : stat->min;
    stat->max = (stat->max < time) ? time : stat->max;
    stat->count++;
}

typedef struct {
    char pad0[0x260];
    int unk260;
    char pad264[8];
    int unk26C;
    void *unk270;
    void *unk274;
} SfTimCnt;

/* Counts one frame put out by the user and has the server look at it. */
int request_movie_clock_counter_step_and_pending_work_candidate(SfdPly *hn) {
    SfdTim *tim;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000122);
    }
    tim = &hn->tim;
    tim->usr_frm_sync++;
    hn->pending = 1;
    return 0;
}

/* Keeps the time of the frame now on screen, counts it and has the server look at it. */
int Sofdec_publish_requested_picture_pair_sequence_and_pending_candidate(SfdPly *hn, int time, int unit) {
    SfdTim *tim;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000125);
    }
    tim = &hn->tim;
    tim->disp_sync_unit = unit;
    tim->disp_sync_time = time;
    tim->disp_sync_cnt++;
    hn->pending = 1;
    return 0;
}
