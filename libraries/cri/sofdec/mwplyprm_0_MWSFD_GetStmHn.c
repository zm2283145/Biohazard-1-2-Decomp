// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_MWSFD_GetStmHn.c */
/* CRI Sofdec player: its input stream.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"

/* The stream that reads the movie file. */
// src: DW4 src/cri/mwplyprm.c MWSFD_GetStmHn
void *MWSFD_GetStmHn(MwsfdPly *ply) {
    return ply->stm;
}
