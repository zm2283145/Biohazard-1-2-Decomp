// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_scan4.c */
/* CRI Sofdec handles: which output ends a movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Sets which output ends the movie (condition 25) by what it plays. */
// src: DW4 src/cri/sfdply.c sfply_AdjustEtrg
void sfply_AdjustEtrg(SfdPly *h) {
    int *c = h->cond;
    unsigned int mask;
    int value;
    mask = 0;
    if (c[SFD_COND_AUDIO] == 1) {
        mask = 1;
    }
    if (c[SFD_COND_VIDEO] == 1) {
        mask |= 2;
    }
    switch (mask) {
    case 1:
        value = 1;
        break;
    case 2:
        value = 2;
        break;
    case 3:
        value = SFSET_GetCond(h, 25);
        break;
    default:
        value = 3;
        break;
    }
    SFSET_SetCond(h, 25, value);
}
