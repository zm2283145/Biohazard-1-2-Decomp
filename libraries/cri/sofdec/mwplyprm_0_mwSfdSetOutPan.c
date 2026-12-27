// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwSfdSetOutPan.c */
/* CRI Sofdec player: setting the sound's pan.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"

char D_00221398[48] = "E1122607 mwSfdSetOutPan: handle is invalid.";

/* Sets the pan of one sound channel. */
// src: DW4 src/cri/mwplyprm.c mwSfdSetOutPan
void mwSfdSetOutPan(MwsfdPly *ply, int channel, int pan) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221398 /* "E1122607 mwSfdSetOutPan: handle is invalid." */);
        return;
    }
    MWSFRNA_SetOutPan(ply, channel, pan);
}
