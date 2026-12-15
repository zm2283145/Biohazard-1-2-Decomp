// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdhdr_scan.c */
/* CRI Sofdec headers (SFHDS): the copy in the seek record.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdhdr.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* The header copy in the seek record; 0 without a record, or once the stream has gone on to a joined movie. */
// src: DW4 src/cri/sfdhdr.c sfhds_GetHd
SfdHdrInf *sfhds_GetHd(SfdPly *hn) {
    if (hn->see.rec == 0) {
        return 0;
    }
    if (SFMPS_GetConcatCnt(hn) > 0) {
        return 0;
    }
    return &hn->see.rec->hdrInf;
}
