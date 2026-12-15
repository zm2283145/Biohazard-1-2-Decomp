// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfd_mps.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfd_mps.c. */
#include "cri/mps_2.h"
#include "cri/sfd_handle.h"

typedef void (*SfmpsElementFn)(void *argument, int element_id);

typedef struct SfmpsWork {
    MpsHandle *decoder;
    int max_video_bound;
    int max_audio_bound;
    int video_pts_baseline;
    int audio_pts_baseline;
    int concat_count;
    int previous_video_stream;
    int previous_audio_stream;
    int first_video_stream;
    int first_audio_stream;
    int selected_video_id;
    int selected_audio_id;
    int delimiter_state;
    SJ *element_outputs[0x44];
    SfmpsElementFn element_callback;
    void *element_argument;
    u8 unknown_14C[0x1C];
} SfmpsWork;

// src: FZERO src/rel/movie_module/sfd_mps.c sfmps_InitWork
void sfmps_InitInf(SfmpsWork *work) {
    int i;

    work->decoder = 0;
    work->max_video_bound = 0;
    work->max_audio_bound = 0;
    work->video_pts_baseline = 0x7FFFFFFF;
    work->audio_pts_baseline = 0x7FFFFFFF;
    work->concat_count = 0;
    work->previous_video_stream = 0x7FFFFFFF;
    work->previous_audio_stream = 0x7FFFFFFF;
    work->first_video_stream = -1;
    work->first_audio_stream = -1;
    work->selected_video_id = -1;
    work->selected_audio_id = -1;
    work->delimiter_state = 0;
    for (i = 0; i < 0x44; i++) {
        work->element_outputs[i] = 0;
    }
    work->element_callback = 0;
    work->element_argument = 0;
}
