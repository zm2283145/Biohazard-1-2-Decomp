// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_scan2.c */
/* CRI Sofdec player: skipping B pictures.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

char D_00221020[48] = "E1122628: mwPlySetBpicSkip: handle is invalid.";

/* With mode 1, B pictures may be skipped when time is short (condition 4 is 0 then, otherwise 1). */
// src: DW4 src/cri/mwplyprm.c mwPlySetBpicSkip
void mwPlySetBpicSkip(MwsfdPly *ply, int mode) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221020 /* "E1122628: mwPlySetBpicSkip: handle is invalid." */);
        return;
    }
    SFD_SetCond(ply->sfd, 4, mode != 1);
}

