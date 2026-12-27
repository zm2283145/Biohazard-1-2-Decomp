// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetTime.c */
/* CRI ADX player: the time played.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

#define ADXT_TIME_RESYNC_MS 60.0f

enum AdxtTmode {
    ADXT_TMODE_STD = 0,
    ADXT_TMODE_NTSC = 1,
    ADXT_TMODE_PAL = 2
};

extern int adxt_vsync_cnt;
extern int adxt_time_mode;
extern int adxt_dbg_time_sw;
extern int adxt_time_unit;
extern float adxt_time_diff;

void ADXT_GetTimeSfreq2(AdxtObj *adxt, int *ncount, int *tscale);
void adxt_time_adjust_trap(void);

char E02080815_ADXT_GetTime_parameter_error[40] = "E02080815 ADXT_GetTime: parameter error";

#ifdef VERSION_F2
int adxt_time_mode = 0;
#endif

/* The time played, as a count and how many of it make a second. In a vertical sync mode it counts vertical syncs
   while the sound plays, and is set right again when it and the sample time are more than 60 ms apart. */
// src: DW4 src/cri/adxt.c ADXT_GetTime
void ADXT_GetTime(AdxtObj *adxt, int *ncount, int *tscale) {
    int nsmpl;
    int sfreq;
    int mode;
    float diff;

    if (adxt == 0 || ncount == 0 || tscale == 0) {
        ADXERR_CallErrFunc1(E02080815_ADXT_GetTime_parameter_error);
        return;
    }
    if (adxt_time_mode == ADXT_TMODE_STD) {
        ADXT_GetTimeSfreq2(adxt, ncount, tscale);
        return;
    }
    adxt_time_diff = 0;
    if (adxt->stat == ADXT_STAT_PLAYING || adxt->stat == ADXT_STAT_DECEND) {
        if (adxt->pause_flag == 0) {
            *ncount = (adxt_vsync_cnt - adxt->vbase) * 100 + adxt->vtime;
        } else {
            *ncount = adxt->vtime;
        }
        ADXT_GetTimeSfreq2(adxt, &nsmpl, &sfreq);
        diff = ((float)nsmpl / (float)sfreq - (float)*ncount / (float)adxt_time_unit) * 1000.0f;
        adxt_time_diff = diff;
        if (diff > ADXT_TIME_RESYNC_MS || diff < -ADXT_TIME_RESYNC_MS) {
            if (adxt_dbg_time_sw == 1) {
                mode = adxt_time_mode;
                adxt_time_mode = ADXT_TMODE_STD;
                ADXT_GetTime(adxt, &nsmpl, &sfreq);
                adxt_time_mode = mode;
                adxt_time_adjust_trap();
            }
            adxt->vtime = (float)nsmpl / (float)sfreq * (float)adxt_time_unit;
            adxt->vbase = adxt_vsync_cnt;
        }
    } else if (adxt->stat == ADXT_STAT_PLAYEND) {
        nsmpl = ADXSJD_GetTotalNumSmpl(adxt->sjd);
        sfreq = ADXSJD_GetSfreq(adxt->sjd);
        nsmpl *= 16 / ADXSJD_GetOutBps(adxt->sjd);
        *ncount = (int)((float)nsmpl / (float)sfreq * (float)adxt_time_unit);
        *ncount += (int)(adxt->vtime + 1);
    } else {
        *ncount = 0;
    }
    *ncount += adxt->time_ofst;
    *tscale = adxt_time_unit;
}
