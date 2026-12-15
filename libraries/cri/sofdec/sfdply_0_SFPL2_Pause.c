// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFPL2_Pause.c */
/* CRI Sofdec handles: counting pauses.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfpl2_PauseExec(SfdPly *h, int mode);

/* Pauses (1), lets go on (0) or moves a frame on (2). Pauses are counted, as the user and a want of data can both ask
   for one: only the first and the last take effect. */
// src: DW4 src/cri/sfdply.c SFPL2_Pause
int SFPL2_Pause(SfdPly *h, unsigned int mode) {
    int r = 0;
    switch (mode) {
    case 2:
        if (h->stat == 4) {
            r = sfpl2_PauseExec(h, mode);
        }
        break;
    case 1:
        if (++h->pauseCnt == mode) {
            r = sfpl2_PauseExec(h, mode);
        }
        break;
    case 0:
        if (--h->pauseCnt == 0) {
            r = sfpl2_PauseExec(h, 0);
        }
        break;
    }
    return r;
}
