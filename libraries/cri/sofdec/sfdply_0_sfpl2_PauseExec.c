// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfpl2_PauseExec.c */
/* CRI Sofdec handles: pausing the clock and the elements.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfpl2_TrPause(SfdPly *h, int value);

/* Passes a pause on to the clock and the audio of a movie that was asked to get prepared or to play. */
// src: DW4 src/cri/sfdply.c sfpl2_PauseExec
int sfpl2_PauseExec(SfdPly *h, int mode) {
    if (h->reqStat != 3 && h->reqStat != 4) {
        return 0;
    }
    SFTIM_Pause(h, mode);
    return sfpl2_TrPause(h, mode);
}
