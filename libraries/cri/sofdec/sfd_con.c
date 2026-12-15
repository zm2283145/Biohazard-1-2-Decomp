// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfd_con.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfd_con.c. */
#define fn_12_22FBC Sofdec_try_dequeue_value_and_latest_shared_rate_candidate
#define fn_12_24950 SFLIB_UnlockCs
#define fn_12_24970 SFLIB_LockCs
#include "cri/mps_2.h"
#include "cri/sfd_handle.h"

/* SFCON_ReadTotSmplQue */
// src: FZERO src/rel/movie_module/sfd_con.c fn_12_22FBC
int fn_12_22FBC(SfdHandle *handle, int *samples, int *sample_rate) {
    SfdTimerState *timer = &handle->timer_state;
    int token;
    int result;

    fn_12_24970(&token);
    if (timer->window_fields[1] - timer->window_fields[2] <= 0) {
        result = 0;
        *samples = -1;
    } else {
        result = 1;
        *sample_rate = timer->window_enabled;
        *samples = timer->window_samples[timer->window_fields[2] % 32];
        timer->window_fields[2]++;
    }
    fn_12_24950(&token);
    return result;
}
