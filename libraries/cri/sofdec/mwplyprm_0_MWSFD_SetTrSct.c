// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_MWSFD_SetTrSct.c */
/* CRI Sofdec player: sectors per transfer.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#ifdef VERSION_F2   /* File 2's names for these */
#define MWSTM_SetTrSct func_00164108
#endif
#include "cri/cri_mwsfd.h"

/* Passes the call on to the stream, which does nothing with it and returns 0. */
// src: DW4 src/cri/mwplyprm.c MWSFD_SetTrSct
int MWSFD_SetTrSct(MwsfdPly *ply) {
    return MWSTM_SetTrSct(ply->stm);
}
