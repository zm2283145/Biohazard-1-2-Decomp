// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_scan6.c */
/* CRI Sofdec video: its set-up for a handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mpv_ob.h" /* Outbreak's layout */

int MPV_SetErrFunc(MpvHn *mpv, void (*fn)(SfdPly *player, int code), void *obj);
int sfmpv_InitInf(SfdPly *player, SfdMpv *mpv);
void sfmpv_ErrFn(SfdPly *player, int code);
int sfmpv_DestroySub(void *handle);

/* Gives the video part of a handle its work and a decoder with its conditions, when the movie has video to play. */
// src: DW4 src/cri/sfmpv.c SFMPV_Create
int SFMPV_Create(SfdPly *player) {
    SfdMpv *mpv = &player->mpv;
    void *dec;
    int ret;
    ret = SFSET_GetCond(player, 5);
    if (ret == 0) {
        return ret;
    }
    player->trn[2].hn.mpv = mpv;
    ret = sfmpv_InitInf(player, mpv);
    if (ret != 0) {
        return ret;
    }
    SFMPVP_Create(player);
    dec = MPV_Create();
    if (dec == 0) {
        return sfd_ReportError(player, 0xFF000F0A);
    }
    if (MPV_SetErrFunc(dec, sfmpv_ErrFn, player) != 0) {
        sfmpv_DestroySub(dec);
        return sfd_ReportError(player, 0xFF000F0B);
    }
    MPV_SetCond(dec, 1, SFSET_GetCond(player, 0));
    MPV_SetCond(dec, 2, SFSET_GetCond(player, 1));
    MPV_SetCond(dec, 3, 0);
    MPV_SetCond(dec, 4, 0);
    MPV_SetCond(dec, 5, 0);
    MPV_SetCond(dec, 6, player->cre.bufFmt);
    MPV_SetCond(dec, 7, 0x7FFFFFFF);
    MPV_SetCond(dec, 8, 0);
    MPV_SetCond(dec, 9, 0);
    mpv->handle = dec;
    return 0;
}
