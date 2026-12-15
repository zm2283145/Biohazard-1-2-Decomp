// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmps_scan7.c */
/* CRI Sofdec stream splitter: switching off the audio or video a movie does not have.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Switches off the audio or the video when no system header announces it: audio once the video output (module 6) is
   ready, video once the audio output (module 7) is. */
// src: DW4 src/cri/sfmps.c sfmps_AdjustAvPlay
void sfmps_AdjustAvPlay(SfdPly *hn) {
    SfdMpsPrm *prm = hn->trn[1].hn.mps;

    if (SFSET_GetCond(hn, SFD_COND_AUDIO) == 1 && prm->audioBound == 0 && SFTRN_GetPrepFlg(hn, 6) != 0) {
        SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
    }
    if (SFSET_GetCond(hn, SFD_COND_VIDEO) == 1 && prm->videoBound == 0 && SFTRN_GetPrepFlg(hn, 7) != 0) {
        SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
    }
}
