// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > cri > sofdec > mwplyprm_0_mwPlySetSpeed_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

char D_002214C8[48] = "E302251: mwPlySetSpeed: handle is invalid.";

/* Sets the movie's playback speed. */
// src: DW4 src/cri/mwplyprm.c mwPlySetSpeed
void mwPlySetSpeed(MwsfdPly *ply, int speed)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002214C8 /* "E302251: mwPlySetSpeed: handle is invalid." */);
        return;
    }
    SFD_SetSpeed(mwPlyGetSfdHn(ply), speed);
}
