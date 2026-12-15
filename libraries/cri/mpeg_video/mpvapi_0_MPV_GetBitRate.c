// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvapi_0_MPV_GetBitRate.c */
/* CRI MPV movie decoder: the bit rate and the picture's attributes.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c. */
#define mpv_ReportError MPVERR_SetCode
#include "cri/mpv_ob.h" /* Outbreak's layout */

/* The stream's bit rate in units of 400 bits a second, as the header gives it. */
// src: DW4 src/cri/mpvapi.c MPV_GetBitRate
int MPV_GetBitRate(MpvHn *mpv, int *bitRate) {
    if (MPVLIB_CheckHn(mpv) != 0) {
        return mpv_ReportError(0, 0xFF03020D);
    }
    *bitRate = mpv->bitRate;
    return 0;
}

/* Copies the stream's picture attributes (84 bytes) to the caller. */
// src: DW4 src/cri/mpvapi.c MPV_GetPicInf
int MPV_copy_public_video_metadata_84_bytes_candidate(MpvHn *mpv, M2vPicAtr *picatr) {
    if (MPVLIB_CheckHn(mpv) != 0) {
        return mpv_ReportError(0, 0xFF03020C);
    }
    *picatr = mpv->picInf;
    return 0;
}
