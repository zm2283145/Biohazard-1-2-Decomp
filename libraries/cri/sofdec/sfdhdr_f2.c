// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfdhdr_f2.c */
/* CRI Sofdec headers: the header known ahead of the stream.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdhdr.c. */
#define SFMPS_GetConcatCnt Sofdec_get_program_context_counter14_candidate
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
