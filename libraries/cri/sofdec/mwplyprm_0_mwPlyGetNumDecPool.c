// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlyGetNumDecPool.c */
/* CRI Sofdec player: frames decoded ahead.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

char D_00221250[56] = "E1122621: mwPlyGetNumDecPool: handle is invalid.";

char D_00221288[32] = "E1121601 mwPlyGetNumDecPool";

/* How many decoded frames wait to be shown. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetNumDecPool
int mwPlyGetNumDecPool(MwsfdPly *ply) {
    int num;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221250 /* "E1122621: mwPlyGetNumDecPool: handle is invalid." */);
        return 0;
    }
    if (SFD_GetNumFrm(ply->sfd, &num) != 0) {
        MWSFSVM_Error(D_00221288 /* "E1121601 mwPlyGetNumDecPool" */);
    }
    return num;
}
