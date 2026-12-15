// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvapi_0_MPV_SkipFrm.c */
/* CRI MPV movie decoder: going to the next picture in memory.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c. */
#define mpv_ReportError MPVERR_SetCode
#include "cri/mpv.h"

/* Finds the next picture, group, sequence header or sequence end in a buffer; *ofst gets its offset,
   or the buffer's length when there is none. */
// src: DW4 src/cri/mpvapi.c MPV_SkipFrm
int MPV_SkipFrm(MpvHn *mpv, SfdSjChunk *buf, int *ofst) {
    char *data;
    int len;
    char *hit;
    int code;

    if (MPVLIB_CheckHn(mpv) != 0) {
        return mpv_ReportError(0, 0xFF03020A);
    }
    data = buf->data;
    len = buf->len;
    hit = MPV_SearchDelim(data, len, 0xCC);
    code = 0xFF030305;
    if (hit == 0) {
        *ofst = len;
    } else {
        *ofst = hit - data;
        code = 0;
    }
    return mpv_ReportError(mpv, code);
}
