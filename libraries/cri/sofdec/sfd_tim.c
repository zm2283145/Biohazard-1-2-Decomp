// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfd_tim.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfd_tim.c. */
#define fn_12_2E9E4 Sofdec_store_audio_synchronization_position_pair_candidate
#include "cri/sfd_handle.h"

/* SFTIM_SetStartTime */
// src: FZERO src/rel/movie_module/sfd_tim.c fn_12_2E9E4
void fn_12_2E9E4(SfdTimerState *state, int value, int scale) {
    state->start_time_value = value;
    state->start_time_scale = scale;
}
