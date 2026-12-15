// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvapi_0_MPV_GetVbvBufSiz.c */
/* CRI MPV movie decoder: the input buffer the stream asks for.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c. */
#define mpv_ReportError MPVERR_SetCode
#include "cri/mpv_ob.h" /* Outbreak's layout */

/* The VBV buffer size in bytes, the VBV delay, and the bytes that delay holds at the bit rate
   (-1 for a variable bit rate). */
// src: DW4 src/cri/mpvapi.c MPV_GetVbvBufSiz
int MPV_GetVbvBufSiz(MpvHn *mpv, int *size, int *delay, int *bytes) {
    if (MPVLIB_CheckHn(mpv) != 0) {
        return mpv_ReportError(0, 0xFF03020F);
    }
    *size = mpv->vbvBufferSize << 11;
    *delay = mpv->vbvDelay;
    if (mpv->bitRate == 0x3FFFF) {
        *bytes = -1;
    } else {
        *bytes = mpv->vbvDelay * mpv->bitRate / 1800;
    }
    return 0;
}
