// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_MWSFD_IsEnableHndl.c */
/* CRI Sofdec player: checking a handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"

/* Not 0 for a handle that is in use. */
// src: DW4 src/cri/mwplyprm.c MWSFD_IsEnableHndl
int MWSFD_IsEnableHndl(MwsfdPly *ply) {
    int used = 0;

    if (ply != 0) {
        used = ply->used;
    }
    return used;
}
