// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_1_scan.c */
/* CRI Sofdec handles: checking the creation parameters.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* -1 when the parameters give no buffer memory or less work memory than a handle takes; SFD_Create reports it. */
// src: DW4 src/cri/sfdply.c sfply_ChkCrePara
int sfply_ChkCrePara(SfdCrePrm *prm) {
    if (prm->bufWork == 0) {
        return -1;
    }
    if (prm->workSize < sizeof(SfdPly) + 32) {      /* 32 for the alignment */
        return -1;
    }
    return 0;
}
