// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > sfadx_f2.c */
/* CRI Sofdec audio: moving the read position.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfadx.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Moves the read position of the audio part's input buffer n bytes on. */
// src: DW4 src/cri/sfadx.c sfadxt_RingAddRead
int sfadxt_RingAddRead(SfdPly *h, int n) {
    int ret = SFBUF_RingAddRead(h, h->trn[3].bufIn, n);
    if (ret != 0) {
        return ret;
    }
    return 0;
}
