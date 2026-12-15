// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_AdjustPrepEnd.c */
/* CRI Sofdec handles: settling the settings of a prepared movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfply_FixAvPlay(SfdPly *h);
void sfply_AdjustSyncMode(SfdPly *h);
void sfply_AdjustEtrg(SfdPly *h);

/* Settles, when the movie is prepared, what it plays, what its clock is and which output ends it. */
// src: DW4 src/cri/sfdply.c sfply_AdjustPrepEnd
void sfply_AdjustPrepEnd(SfdPly *h) {
    sfply_FixAvPlay(h);
    sfply_AdjustSyncMode(h);
    sfply_AdjustEtrg(h);
}
