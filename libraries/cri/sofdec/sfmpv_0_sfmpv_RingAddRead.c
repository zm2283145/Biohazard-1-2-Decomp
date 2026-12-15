// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_0_sfmpv_RingAddRead.c */
/* CRI Sofdec video: moving the read position.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Moves the read position of the video part's input buffer n bytes on. */
// src: DW4 src/cri/sfmpv.c sfmpv_RingAddRead
int sfmpv_RingAddRead(SfdPly *player, int n) {
    int ret = SFBUF_RingAddRead(player, player->trn[2].bufIn, n);

    if (ret != 0) {
        return ret;
    }
    return 0;
}
