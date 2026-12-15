// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_MWSFD_GetLscHn.c */
/* CRI Sofdec player: its list of files to play.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"

/* The list of files (LSC) the player plays without a gap. */
// src: DW4 src/cri/mwplyprm.c MWSFD_GetLscHn
struct LscObj *MWSFD_GetLscHn(MwsfdPly *ply) {
    return ply->lsc;
}
