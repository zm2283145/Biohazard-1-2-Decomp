// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_StatPrep.c */
/* CRI Sofdec handles: the step of a movie getting prepared.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfply_IsPrepEnd(SfdPly *h);
void sfply_AdjustPrepEnd(SfdPly *h);
int sfply_IsStartSync(SfdPly *h);
int sfply_TrStart(SfdPly *h);

/* The step of a movie that is getting prepared: once it is, goes on to the state asked for, starting the outputs for
   playing. */
// src: DW4 src/cri/sfdply.c sfply_StatPrep
int sfply_StatPrep(SfdPly *h) {
    int st = h->stat;
    int req = h->reqStat;
    if (sfply_IsPrepEnd(h) == 0) {
        return st;
    }
    sfply_AdjustPrepEnd(h);
    switch (req) {
    case 2:
        st = 2;
        break;
    case 3:
        st = 3;
        break;
    case 4:
    case 6:
        if (sfply_IsStartSync(h) != 0) {
            st = 4;
            sfply_TrStart(h);
        } else {
            st = 3;
        }
        break;
    }
    return st;
}
