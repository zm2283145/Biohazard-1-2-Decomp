// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_MWSFD_SetCond.c */
/* CRI Sofdec player: setting a Sofdec condition.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

/* Sets a condition of the player's Sofdec handle, or the library's default without a player. */
// src: DW4 src/cri/mwplyprm.c MWSFD_SetCond
void MWSFD_SetCond(MwsfdPly *ply, int param, int value) {
    void *sfd = 0;

    if (ply != 0) {
        sfd = ply->sfd;
    }
    SFD_SetCond(sfd, param, value);
}
