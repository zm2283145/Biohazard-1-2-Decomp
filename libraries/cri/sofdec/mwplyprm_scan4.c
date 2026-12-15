// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_scan4.c */
/* CRI Sofdec player: the input buffer's size.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/mwply_ob.h" /* Outbreak's layout of the player handle */

/* The size of the player's input buffer in bytes. */
// src: DW4 src/cri/mwplyprm.c MWSFD_GetInputSjBufSize
int MWSFD_GetInputSjBufSize(MwsfdPly *ply) {
    return ply->inputBufSize;
}
