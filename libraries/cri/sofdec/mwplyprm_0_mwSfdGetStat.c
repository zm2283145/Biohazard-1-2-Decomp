// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwSfdGetStat.c */
/* CRI Sofdec player: its state.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

char D_00221198[40] = "W2004 mwSfdGetStat: handle is invalid";

/* The player's state. In state 2 the Sofdec handle decides: its states 4 and 6 stay 2 (playing), a negative one
   gives 4 (error), any other 1 (getting ready). */
// src: DW4 src/cri/mwplyprm.c mwSfdGetStat
int mwSfdGetStat(MwsfdPly *ply) {
    int stat;
    int sfdStat;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFLIB_SetErrCode(-12);
        MWSFSVM_Error(D_00221198 /* "W2004 mwSfdGetStat: handle is invalid" */);
        return 0;
    }
    stat = ply->stat;
    if (stat == MWSFD_STAT_PLAYING) {
        sfdStat = SFD_GetHnStat(ply->sfd);
        if (sfdStat == 4 || sfdStat == 6) {
            return MWSFD_STAT_PLAYING;
        }
        return (sfdStat < 0) ? MWSFD_STAT_ERROR : MWSFD_STAT_PREP;
    }
    return stat;
}
