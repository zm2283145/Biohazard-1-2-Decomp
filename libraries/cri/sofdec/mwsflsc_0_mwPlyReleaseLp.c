// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_0_mwPlyReleaseLp.c */
/* CRI Sofdec player: ending a loop.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c. */
#include "cri/cri_mwsfd.h"

void mwPlySetLpFlg(MwsfdPly *ply, int loop);
void mwPlyReleaseSeamless(MwsfdPly *ply);

char D_00221EE0[48] = "E1122631: mwPlyReleaseLp: handle is invalid.";

/* Lets a looping movie end after the current round. */
// src: DW4 src/cri/mwsflsc.c mwPlyReleaseLp
void mwPlyReleaseLp(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221EE0 /* "E1122631: mwPlyReleaseLp: handle is invalid." */);
        return;
    }
    mwPlySetLpFlg(ply, 0);
    mwPlyReleaseSeamless(ply);
}
