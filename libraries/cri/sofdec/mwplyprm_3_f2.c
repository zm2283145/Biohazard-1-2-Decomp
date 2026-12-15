// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwplyprm_3_f2.c */
/* CRI Sofdec player: settings kept as Sofdec conditions, named by number. */
#include "cri/mwply.h"
#include "cri/sfd.h"

/* Sets how the movie player times its frames (Sofdec condition 44). */
// src: DW4 src/cri/mwplyprm.c MWSFD_AdjustGetFrmTiming
void MWSFD_AdjustGetFrmTiming(MwsfdPly *ply, int value) {
    SFD_SetCond(ply->sfd, 44, value);
}

/* Switches "never skip a frame" on or off (Sofdec condition 39). */
// src: DW4 src/cri/mwplyprm.c mwPlySetNeverSkip
void mwPlySetNeverSkip(MwsfdPly *ply, int on) {
    void *sfd = ply->sfd;

    if (on == 1) {
        SFD_SetCond(sfd, 39, 1);
        return;
    }
    SFD_SetCond(sfd, 39, 0);
}

/* Sets Sofdec condition 36 of the movie player. */
/* match: ply->sfd is read before the test for 0, as in the game; reading it inside the if gives other code. */
// src: DW4 src/cri/mwplyprm.c mwPlyEntryDecExecCb
void mwPlyEntryDecExecCb(MwsfdPly *ply, int value) {
    void *sfd = ply->sfd;

    if (ply != 0) {
        SFD_SetCond(sfd, 36, value);
    }
}

/* Sets Sofdec condition 37 of the movie player. */
/* match: as mwPlyEntryDecExecCb. */
// src: DW4 src/cri/mwplyprm.c mwPlyEntryDecSkipCb
void mwPlyEntryDecSkipCb(MwsfdPly *ply, int value) {
    void *sfd = ply->sfd;

    if (ply != 0) {
        SFD_SetCond(sfd, 37, value);
    }
}
