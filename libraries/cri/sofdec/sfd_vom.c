// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfd_vom.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfd_vom.c. */
#define fn_12_21D70 SFBUF_VfrmAddRead
#define fn_12_2FB5C Sofdec_release_video_output_picture_through_selected_input_stream_candidate
#include "cri/sfd_handle.h"

typedef struct SfdFrameTime SfdFrameTime;

extern int fn_12_21D70(SfdHandle *handle, int buffer, int amount);

int fn_12_2FB5C(SfdHandle *handle, int parameter, int value);

/* SFVOM_AddRead */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FB5C
int fn_12_2FB5C(SfdHandle *handle, int parameter, int value) {
    return fn_12_21D70(handle, handle->transports[6].parameter_10, parameter);
}
