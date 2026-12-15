// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_pl2_f2.c */
/* CRI Sofdec library: the audio and video channel to play.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_pl2.c. */

typedef struct SfdHandle SfdHandle;

int SFLIB_CheckHn(SfdHandle *handle);
int sfd_ReportError(SfdHandle *handle, int code);
void SFSET_SetCond(SfdHandle *handle, int condition, int value);

/* Picks the audio channel of the movie (condition 0x1E). An invalid handle is an error. */
// src: FZERO src/rel/movie_module/sfd_pl2.c fn_12_2AD10
int SFD_SetAudioCh(SfdHandle *handle, int channel) {
    if (SFLIB_CheckHn(handle) != 0) {
        return sfd_ReportError(0, 0xFF000145);
    }
    SFSET_SetCond(handle, 0x1E, channel);
    return 0;
}

/* Picks the video channel of the movie (condition 0x1D). An invalid handle is an error. */
// src: FZERO src/rel/movie_module/sfd_pl2.c fn_12_2ACA8
int SFD_SetVideoCh(SfdHandle *handle, int channel) {
    if (SFLIB_CheckHn(handle) != 0) {
        return sfd_ReportError(0, 0xFF000146);
    }
    SFSET_SetCond(handle, 0x1D, channel);
    return 0;
}
