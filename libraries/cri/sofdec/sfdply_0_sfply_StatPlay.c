// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_StatPlay.c */
/* CRI Sofdec handles: the step of a playing movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfply_ChkBpa(SfdPly *h);
int sfply_ChkFin(SfdPly *h);

/* The step of a playing movie: looks for its end and for a want of data. */
// src: DW4 src/cri/sfdply.c sfply_StatPlay
int sfply_StatPlay(SfdPly *h) {
    int req;
    int st;
    if (sfply_ChkFin(h) != 0 || sfply_ChkBpa(h) != 0) {
        return h->stat;
    }
    req = h->reqStat;
    st = h->stat;
    if (req >= 2) {
        if (req < 5) {
            return st;
        }
        if (req == 6) {
            st = 6;
        }
    }
    return st;
}
