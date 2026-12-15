// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_scan2.c */
/* CRI Sofdec seeking (SFSEE): how much of the input was read.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* How many bytes of the movie's input were read; -1 when that is not known. */
// src: DW4 src/cri/sfdrec.c sfsee_GetInSjReadTot
int sfsee_GetInSjReadTot(SfdPly *hn) {
    SfdTrnSlot *trn = hn->trn;
    SfdBufEnt *bufs = hn->buf;
    SfdBufEnt *buf = &bufs[trn->bufOut[0]];
    int total;

    trn = &trn[buf->outTr];
    total = trn->readTot;
    if (total < 0) {
        total = -1;
    }
    return total;
}
