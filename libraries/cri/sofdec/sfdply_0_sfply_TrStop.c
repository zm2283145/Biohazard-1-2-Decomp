// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_TrStop.c */
/* CRI Sofdec handles: stopping the outputs.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Stops the audio output of a playing movie and goes back to the stopped state. */
// src: DW4 src/cri/sfdply.c sfply_TrStop
int sfply_TrStop(SfdPly *h) {
    int result;
    if (h->stat == 4) {
        result = SFTRN_CallTrtTrif(h, 7, 7, 0, 0);
        if (result != 0) {
            return result;
        }
    }
    h->stat = 1;
    h->reqStat = 1;
    return 0;
}
