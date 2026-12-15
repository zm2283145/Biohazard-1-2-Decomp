// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_scan7.c */
/* CRI Sofdec video: the length of a stream that has ended.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c. */
#define SFCON_ReadTotSmplQue Sofdec_try_dequeue_value_and_latest_shared_rate_candidate
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

/* The stream's length by its pictures: from its start time to one frame after the last picture's time code; 0 without
   a picture. */
// src: DW4 src/cri/sfmpv.c sfmpv_CalcVideoTotTime
int sfmpv_CalcVideoTotTime(SfdPly *player) {
    SfdTimeRec *state = &player->tim.state;
    SfdTimeCode tc;
    int position;
    int size;
    if (player->tim.best.valid == 0) {
        return 0;
    }
    tc = player->tim.best.tc;
    tc.add++;
    SFTIM_Tc2Time(&tc, &position, &size);
    return position - state->time;
}

/* The stream's length by its sound: the time of all samples so far, less the time already counted for the streams
   joined before, and 0 at the least; -1 when the number of samples is not known yet. */
// src: DW4 src/cri/sfmpv.c sfmpv_CalcAudioTotTime
int sfmpv_CalcAudioTotTime(SfdPly *player) {
    SfdTim *timer = &player->tim;
    int samples;
    int rate;
    int unit;
    int t;

    if (player->cre.trnConfig->fns[3] != sfadx_handler) {
        samples = 0;
        rate = 44100;
    } else if (SFCON_ReadTotSmplQue(player, &samples, &rate) == 0) {
        return -1;
    }
    unit = player->tim.state.unit;
    timer->queue.samples += samples;
    t = UTY_MulDiv(timer->queue.samples, unit, rate) - timer->tally.total;
    if (t < 0) {
        t = 0;
    }
    return t;
}
