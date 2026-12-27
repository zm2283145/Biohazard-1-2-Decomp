// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlySetEmptyBpicSkip.c */
/* CRI Sofdec player: skipping empty B pictures.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

#define SFD_COND_EMPTY_BPIC_SKIP 7

char D_00221430[56] = "E1122627: mwPlySetEmptyBpicSkip: handle is invalid.";

/* With mode 1, B pictures without data may be skipped (the condition is 0 then, otherwise 1). */
// src: DW4 src/cri/mwplyprm.c mwPlySetEmptyBpicSkip
void mwPlySetEmptyBpicSkip(MwsfdPly *ply, int mode) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221430 /* "E1122627: mwPlySetEmptyBpicSkip: handle is invalid." */);
        return;
    }
    SFD_SetCond(mwPlyGetSfdHn(ply), SFD_COND_EMPTY_BPIC_SKIP, mode != 1);
}
