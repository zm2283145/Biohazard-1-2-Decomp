// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfmps_2_f2.c */
/* CRI Sofdec stream splitter: moving the read position.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Moves the read position of the splitter's input buffer len bytes on. */
// src: DW4 src/cri/sfmps.c sfmps_RingAddRead
int sfmps_RingAddRead(SfdPly *hn, int len) {
    int ret = SFBUF_RingAddRead(hn, hn->trn[1].bufIn, len);
    if (ret != 0) {
        return ret;
    }
    return 0;
}
