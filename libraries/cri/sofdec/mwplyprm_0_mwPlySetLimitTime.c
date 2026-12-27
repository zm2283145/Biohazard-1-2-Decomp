// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlySetLimitTime.c */
/* CRI Sofdec player: the time limit.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"

#define SFD_COND_LIMIT_TIME 54

char D_00221168[48] = "E1122625: mwPlySetLimitTime: handle is invalid.";

/* Sets the time limit in seconds; the condition is in milliseconds. */
// src: DW4 src/cri/mwplyprm.c mwPlySetLimitTime
void mwPlySetLimitTime(MwsfdPly *ply, int sec) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221168 /* "E1122625: mwPlySetLimitTime: handle is invalid." */);
        return;
    }
    MWSFD_SetCond(ply, SFD_COND_LIMIT_TIME, sec * 1000);
}
