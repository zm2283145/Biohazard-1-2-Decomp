// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_MWSFD_GetFlowLimit.c */
/* CRI Sofdec player: how little data may be left before reading goes on.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"

/* Gives how little data may be left before reading goes on, and the upper limit set with it. */
// src: DW4 src/cri/mwplyprm.c MWSFD_GetFlowLimit
void MWSFD_GetFlowLimit(MwsfdPly *ply, int *limit, int *cap) {
    MWSTM_GetFlowLimit(ply->stm, limit, cap);
}
