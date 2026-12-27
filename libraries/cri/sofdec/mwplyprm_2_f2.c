// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > cri > sofdec > mwplyprm_2_f2.c */
/* CRI Sofdec player: the sound volume.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#define mwSfdGetOutVol func_001601B8
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

char D_00227F68[48] = "E1122606 mwSfdGetOutVol: handle is invalid.";

/* The volume of the movie's sound. 0, after an error report, when the player handle is not valid. */
// src: DW4 src/cri/mwplyprm.c mwSfdGetOutVol
int mwSfdGetOutVol(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227F68 /* "E1122606 mwSfdGetOutVol: handle is invalid." */);
        return 0;
    }
    return MWSFRNA_GetOutVol(ply);
}
