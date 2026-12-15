// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfply_scan4.c */
/* CRI Sofdec player: when reading goes on.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfply.c. */
#ifndef VERSION_F2   /* File 1's name for it */
#define MWSFD_SetFlowLimit func_0015FC58
#endif
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

/* Has reading go on when less than 80% of the input buffer is full. */
// src: DW4 src/cri/mwsfply.c MWSFPLY_SetFlowLimit
void MWSFPLY_SetFlowLimit(MwsfdPly *ply) {
    int size = ply->inputBufSize;

    MWSFD_SetFlowLimit(ply, size * 0.8, size);
}
