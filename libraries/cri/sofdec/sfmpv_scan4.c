// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_scan4.c */
/* CRI Sofdec video: seeking.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfmpv_ReprocessShc(SfdPly *player, SfdMpv *mpv, int *ok);

/* After a seek, decodes the kept sequence header again and sets where decoding may start: at a sequence header, or
   also at a group of pictures when the header was there and condition 48 allows it. */
// src: DW4 src/cri/sfmpv.c SFMPV_Seek
int SFMPV_Seek(SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    int flag[4];
    int status;
    status = sfmpv_ReprocessShc(player, mpv, flag);
    if (status != 0) {
        return status;
    }
    mpv->picstat = 2;
    if (flag[0] == 0 || SFSET_GetCond(player, 48) == 0) {
        mpv->dlmmask = 192;
    } else {
        mpv->dlmmask = 200;
    }
    return 0;
}
