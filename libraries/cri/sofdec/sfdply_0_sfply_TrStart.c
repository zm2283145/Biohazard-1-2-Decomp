// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_TrStart.c */
/* CRI Sofdec handles: starting the outputs.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Starts the audio output. */
// src: DW4 src/cri/sfdply.c sfply_TrStart
int sfply_TrStart(SfdPly *h) {
    int result = SFTRN_CallTrtTrif(h, 7, 6, 0, 0);

    if (result != 0) {
        return result;
    }
    return 0;
}
