// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwSfdGetTime.c */
/* CRI Sofdec player: the playing time.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

char D_002212E0[48] = "E1122603 mwSfdGetTime; handle is invalid.";

char D_00221310[40] = "E2006 mwSfdGetTime; can't get time";

/* The playing time, as count/unit seconds; 0/1 for a bad handle, a failed read or a negative count. */
// src: DW4 src/cri/mwplyprm.c mwSfdGetTime
void mwSfdGetTime(MwsfdPly *ply, int *count, int *unit) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002212E0 /* "E1122603 mwSfdGetTime; handle is invalid." */);
        *count = 0;
        *unit = 1;
        return;
    }
    if (SFD_GetTime(ply->sfd, count, unit) != 0) {
        MWSFLIB_SetErrCode(-309);
        MWSFSVM_Error(D_00221310 /* "E2006 mwSfdGetTime; can't get time" */);
        *count = 0;
        *unit = 1;
    }
    if (*count < 0) {
        *count = 0;
        *unit = 1;
    }
}
