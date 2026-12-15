// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_MWSFD_SetRdSct.c */
/* CRI Sofdec player: sectors per read.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"

/* Sets how many sectors the stream reads at a time. */
// src: DW4 src/cri/mwplyprm.c MWSFD_SetRdSct
int MWSFD_SetRdSct(MwsfdPly *ply, int value) {
    return MWSTM_SetRdSct(ply->stm, value);
}
