// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > mwplyprm_0_MWSFD_GetPlyInf_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

/* Reads the movie's playback counters. */
// src: DW4 src/cri/mwplyprm.c MWSFD_GetPlyInf
void MWSFD_GetPlyInf(MwsfdPly *ply, SfdPlyInf *inf)  {
    SFD_GetPlyInf(ply->sfd, inf);
}
