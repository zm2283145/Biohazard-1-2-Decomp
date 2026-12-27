// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sftim_scan4.c */
/* CRI Sofdec clock: the vertical blank, the application's clocks and where the video starts.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

void sftim_HnVbIn(SfdPly *hn);

extern int D_00211754;

int D_00211750 = 0;

/* Counts a vertical blank and moves every handle's clock on. */
// src: DW4 src/cri/sftim.c SFTIM_VbIn
void SFTIM_VbIn(void) {
    SfdTimLib *lib = &sfd_lib.tim;
    int i;
    lib->vcount++;
    for (i = 0; i < 8; i++) {
        SfdPly *hn = sfd_lib.hn[i];
        if (hn != 0) {
            sftim_HnVbIn(hn);
        }
    }
}

/* Takes a function of the caller's as the clock (condition 15 is 4 from then on, also for no function). */
// src: DW4 src/cri/sftim.c SFD_SetUsrTimeFn
int SFD_SetUsrTimeFn(void *sfd, SfdTimeFn fn) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000123);
    }
    SFTIM_SetTimeFn(hn, fn, 4);
    SFSET_SetCond(hn, 15, 4);
    return 0;
}

/* Where the video starts, in samples at rate: the time of the first picture to show or else of the last picture
   skipped before it; -1 when neither is known. *useOfs says whether it was the first. */
int Sofdec_choose_available_video_position_pair_and_convert_to_audio_rate_candidate(SfdTim *tim, int rate,
                                                                                   int *useOfs) {
    SfdTimeRec *ofs = &tim->vofst;
    SfdTimeRec *start = &tim->latest;
    int time;
    int unit;
    int r;
    int valid = ofs->valid;

    *useOfs = valid;
    if (valid != 0) {
        time = ofs->time;
        unit = ofs->unit;
    } else if (start->time >= 0) {
        time = start->time;
        unit = start->unit;
    } else {
        return -1;
    }
    r = UTY_MulDiv(time, rate, unit);
    D_00211750 = time;
    D_00211754 = r;
    return r;
}

/* Takes the application's clock (conditions 15 and 71), or goes back to the sound as the clock when there is none. */
int SFD_SetExtClockFn(void *sfd, SfdExtClockFn get) {
    SfdPly *hn = sfd;
    SfdTim *tim;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000129);
    }
    tim = &hn->tim;
    if (get != 0) {
        tim->clock_get = get;
        SFSET_SetCond(hn, 15, 5);
        SFSET_SetCond(hn, 71, 0);
    } else {
        SFSET_SetCond(hn, 71, 1);
        SFSET_SetCond(hn, 15, 1);
        tim->clock_get = 0;
    }
    return 0;
}

/* Turns a time code without dropped frame numbers into a time in 1/1000 frames, at rate frames per 1000 seconds. */
void sftim_Tc2TimeN(unsigned int rate, SfdTimeCode *tc, int *ticks, int *out_rate) {
    int hours = tc->hour * rate;
    int minutes = tc->minute * rate;
    int frames = tc->frame + tc->add;

    *ticks = tc->second * rate + frames * 1000 + (hours * 3600 + minutes * 60);
    *out_rate = rate;
}
