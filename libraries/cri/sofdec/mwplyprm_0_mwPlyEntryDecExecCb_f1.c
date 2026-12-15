// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > mwplyprm_0_mwPlyEntryDecExecCb_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

/* Sets Sofdec condition 36 of the movie player. */
/* match: retail reads ply->sfd before the NULL test (load in the branch
 * delay slot); testing first and loading inside the branch does not match. */
// src: DW4 src/cri/mwplyprm.c mwPlyEntryDecExecCb
void mwPlyEntryDecExecCb(MwsfdPly *ply, int value)  {
    void *sfd = ply->sfd;

    if (ply != 0) {
        SFD_SetCond(sfd, 36, value);
    }
}
