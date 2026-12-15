// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvapi_0_MPV_GetLinkFlg.c */
/* CRI MPV movie decoder: the group-of-pictures flags.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c. */
#define mpv_ReportError MPVERR_SetCode
#include "cri/mpv_ob.h" /* Outbreak's layout */

/* The group-of-pictures flags "closed" and "broken link". */
// src: DW4 src/cri/mpvapi.c MPV_GetLinkFlg
int MPV_GetLinkFlg(MpvHn *mpv, int *inf3, int *inf4) {
    if (MPVLIB_CheckHn(mpv) != 0) {
        return mpv_ReportError(0, 0xFF03020E);
    }
    *inf3 = mpv->closedGop;
    *inf4 = mpv->brokenLink;
    return 0;
}
