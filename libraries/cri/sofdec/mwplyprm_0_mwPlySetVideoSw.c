// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlySetVideoSw.c */
/* CRI Sofdec player: the decoder's "adjust Y16" condition. DW4's mwPlySetVideoSw has the same code.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

#define MPV_COND_ADJUST_Y16 5

// src: DW4 src/cri/mwplyprm.c mwPlySetVideoSw

/* Sets the decoder's condition 5 ("adjust Y16"). */
void mwPlySetAdjustY16(MwsfdPly *ply, int value) {
    SFD_SetMpvCond(ply->sfd, MPV_COND_ADJUST_Y16, value);
}
