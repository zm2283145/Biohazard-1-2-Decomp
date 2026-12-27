// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlyGetSfdHn.c */
/* CRI Sofdec player: its Sofdec handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"

char D_00220F58[48] = "E1122640: mwPlyGetSfdHn: handle is invalid.";

/* The Sofdec handle under the player; 0 for a bad handle. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetSfdHn
void *mwPlyGetSfdHn(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220F58 /* "E1122640: mwPlyGetSfdHn: handle is invalid." */);
        return 0;
    }
    return ply->sfd;
}

