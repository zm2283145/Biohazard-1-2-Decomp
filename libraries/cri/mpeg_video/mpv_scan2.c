// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpv_scan2.c */
/* CRI MPV movie decoder: setting up a handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpv.c. */
#define mpv_ResetErr MPVERR_InitErrInf
#include "cri/mpv_ob.h" /* Outbreak's layout */
#include "cri/mps.h"

extern MpvLib mpv_lib;
void mpv_BindHnBuffers(MpvHn *hn);
void mpv_ResetPicInf(M2vPicAtr *inf);

/* Sets up a handle with the library's buffers and default conditions, without errors, user data or a picture. */
// src: DW4 src/cri/mpv.c mpvlib_InitHn
MpvHn *mpvlib_InitHn(MpvHn *hn) {
    int i;

    mpv_BindHnBuffers(hn);
    hn->rsv = 0;
    UTY_MemcpyDword(hn->cond, mpv_lib.cond, MPV_COND_MAX);
    mpv_ResetErr(&hn->err);
    mpv_ResetPicInf(&hn->picInf);
    hn->skipReq = 0;
    hn->skipCnt = 0;
    hn->maxCount = hn->cond[7];
    hn->strmType = 0;
    hn->stc[0] = 0;
    hn->stc[1] = 0;
    hn->stc[2] = 0;
    hn->idcPrec = 0;
    for (i = 0; i < 4; i++) {
        MPV_SetUsrSj(hn, i, 0, 0, 0);
    }
    MPV_SetPicUsrBuf(hn, 0, 0);
    hn->stat = MPV_HN_USED;
    return hn;
}
