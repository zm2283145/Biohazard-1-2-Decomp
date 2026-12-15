// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sftim_scan.c */
/* CRI Sofdec clock: reading the time and deciding when a frame is due. The casts to volatile stand for members that
   the vertical blank interrupt changes; SfdTim does not declare them so.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

void sftim_GetVtimeTmr(SfdPly *hn, SfdTim *tim, int *pos, int *rate);
int sftim_GetTimeNone(void *sfd, int *time, int *unit);
void SFTIM_IsExecTime(SfdPly *hn, int time, int unit, int *decision, int delay);
void sftim_IsTakeOffExecTime(SfdPly *hn, int time, int unit, int *decision);
void sftim_IsGrExecTime(SfdPly *hn, int *decision, float t, float ref);

/* Whether the start counter runs: it has been started and the movie is to play. */
// src: DW4 src/cri/sftim.c sftim_IsVbinStIncre
int sftim_IsVbinStIncre(SfdPly *hn, SfdTim *tim) {
    if (*(volatile int *)&tim->count == -1) {
        return 0;
    }
    return hn->reqStat == 4;
}

/* Whether the sound has stood still for more seconds than condition 51 allows (0 turns the test off). */
// src: DW4 src/cri/sftim.c sftim_IsAudioStagnant
int sftim_IsAudioStagnant(SfdPly *hn) {
    int pos;
    int rate;
    int threshold;
    if (SFSET_GetCond(hn, 6) == 0) {
        return 0;
    }
    threshold = SFSET_GetCond(hn, 51);
    if (threshold == 0) {
        return threshold;
    }
    sftim_GetVtimeTmr(hn, &hn->tim, &pos, &rate);
    return threshold < pos / rate;
}

/* Reads the clock that condition 15 chooses; without one, the movie has no time. */
// src: DW4 src/cri/sftim.c SFTIM_GetNowTime
int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit) {
    char guard[16];
    SfdTimeFn *table;
    SfdTimeFn fn;
    int ret;
    sfd_Lock(guard);
    table = hn->tim.timefn;
    table += SFSET_GetCond(hn, 15);
    fn = *table;
    if (fn == 0) {
        fn = sftim_GetTimeNone;
    }
    ret = fn(hn, time, unit);
    sfd_Unlock(guard);
    return ret;
}

/* The time by the count of vertical blanks. */
// src: DW4 src/cri/sftim.c sftim_GetTimeVsync
int sftim_GetTimeVsync(void *sfd, int *time, int *unit) {
    SfdPly *hn = sfd;
    int r = SFTIM_ChkRegularTime(hn, time, unit);
    SfdTim *tim = &hn->tim;
    if (r == 0) {
        return r;
    }
    *time = tim->stream_pos;
    *unit = sfd_lib.tim.vrate;
    return 0;
}

/* Sets a function of the caller's that decides which pictures to skip. */
// src: DW4 src/cri/sftim.c SFD_SetUsrIsSkipFn
int SFD_SetUsrIsSkipFn(void *sfd, SfdIsSkipFn fn) {
    SfdPly *hn = sfd;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000124);
    }
    hn->tim.isSkipFn = fn;
    return 0;
}

/* The frame rate at the present playback speed, in frames per 1000 seconds, -1 while it is not known. */
// src: DW4 src/cri/sftim.c SFD_GetPlayFps
int SFD_GetPlayFps(SfdPly *hn, int *out) {
    SfdTim *tim;
    int type;
    *out = -1;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000118);
    }
    type = hn->mvInf.frameRate;
    tim = &hn->tim;
    if (type == 0) {
        return 0;
    }
    *out = UTY_MulDiv(SFTIM_prate[type], tim->speed, 1000);
    return 0;
}

/* Whether the time to take a frame with this display time has come; always when condition 14 is set. */
// src: DW4 src/cri/sftim.c SFTIM_IsGetFrmTimeTunit
int SFTIM_IsGetFrmTimeTunit(void *sfd, int time, int unit) {
    SfdPly *hn = sfd;
    int *cond = hn->cond;
    int verdict;
    if (cond[14] != 0) {
        return 1;
    }
    SFTIM_IsExecTime(hn, time, unit, &verdict, cond[44]);
    return verdict;
}

/* Whether the time to draw a frame with this display time has come, for programs that take frames early (condition
   14); always without it. */
// src: DW4 src/cri/sftim.c SFD_IsDrawTime
int SFD_IsDrawTime(SfdPly *hn, int time, int unit, int *verdict) {
    int refused;
    int *cond;
    *verdict = 0;
    refused = SFLIB_CheckHn(hn);
    cond = hn->cond;
    if (refused != 0) {
        return sfd_ReportError(0, 0xFF000126);
    }
    if (cond[14] == 0) {
        *verdict = 1;
        return 0;
    }
    if (hn->reqStat != 4) {
        *verdict = 0;
        return 0;
    }
    SFTIM_IsExecTime(hn, time, unit, verdict, cond[45]);
    return 0;
}

/* Whether a display time has come, looking delay vertical blanks ahead. Without a clock it always has; before the
   clock runs sftim_IsTakeOffExecTime decides. */
// src: DW4 src/cri/sftim.c SFTIM_IsExecTime
void SFTIM_IsExecTime(SfdPly *hn, int time, int unit, int *decision, int delay) {
    SfdTimLib *lib = &sfd_lib.tim;
    int t, u;
    float vt;
    float at;
    SFTIM_GetTime(hn, &t, &u);
    if (u == 1) {
        if (t == -2) {
            *decision = 1;
            return;
        }
        sftim_IsTakeOffExecTime(hn, time, unit, decision);
        return;
    }
    t += u * delay / lib->vrate;
    vt = (float)time * 10000.0f / (float)unit;
    at = (float)t * 10000.0f / (float)u;
    if (hn->cond[SFD_COND_SYNCMODE] != 1) {
        sftim_IsGrExecTime(hn, decision, vt, at);
        return;
    }
    if (vt <= at) {
        *decision = 1;
    } else {
        *decision = 0;
    }
}
