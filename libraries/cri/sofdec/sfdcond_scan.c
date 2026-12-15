// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdcond_scan.c */
/* CRI Sofdec: setting a condition, the server's times, an element's handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdcond.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfset_IsCondValid(SfdPly *hn, int index, int value);

/* Sets a condition the handle uses now. */
// src: DW4 src/cri/sfdcond.c SFSET_SetCond
void SFSET_SetCond(void *sfd, int index, int value) {
    SfdPly *hn = sfd;
    if (sfset_IsCondValid(hn, index, value) != 0) {
        hn->cond[index] = value;
    }
}

/* How long the server's steps took, the first entry together with the next three. An invalid handle is an error. */
// src: DW4 src/cri/sfdcond.c SFD_GetTmrInf
int SFD_GetTmrInf(SfdPly *hn, SfdTmrInf *inf) {
    int i;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF00011A);
    }
    *inf = hn->tmr;
    for (i = 1; i < 4; i++) {
        inf->tsum[0].sum += inf->tsum[i].sum;
        inf->tsum[0].min = (inf->tsum[i].min < inf->tsum[0].min) ? inf->tsum[i].min : inf->tsum[0].min;
        inf->tsum[0].max = (inf->tsum[0].max < inf->tsum[i].max) ? inf->tsum[i].max : inf->tsum[0].max;
        inf->tsum[0].count += inf->tsum[i].count;
    }
    return 0;
}

/* The first word of an element's work; 0 when it has none. */
// src: DW4 src/cri/sfdcond.c SFSET_GetTrHn
void SFSET_GetTrHn(SfdPly *hn, int index, int *out) {
    int *value = hn->trn[index].hn.obj;

    if (value == 0) {
        *out = 0;
        return;
    }
    *out = *value;
}
