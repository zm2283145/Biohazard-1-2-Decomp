// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlySetAudioSw.c */
/* CRI Sofdec player: the sound switch.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

#define SFD_COND_AUDIO_SW 6

char D_00220F28[48] = "E1122617 mwPlySetAudioSw: handle is invalid.";

/* Switches the movie's sound on or off. */
// src: DW4 src/cri/mwplyprm.c mwPlySetAudioSw
void mwPlySetAudioSw(MwsfdPly *ply, int sw) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220F28 /* "E1122617 mwPlySetAudioSw: handle is invalid." */);
        return;
    }
    SFD_SetCond(ply->sfd, SFD_COND_AUDIO_SW, sw);
}

