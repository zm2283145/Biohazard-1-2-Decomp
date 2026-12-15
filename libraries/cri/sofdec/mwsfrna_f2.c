// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfrna_f2.c */
/* CRI Sofdec player: the sound position.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfrna.c. */
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/mwply_ob.h" /* Outbreak's layout */

/* The left to right position of a channel of the movie's sound. */
// src: DW4 src/cri/mwsfrna.c MWSFRNA_GetOutPan
int MWSFRNA_GetOutPan(MwsfdPly *ply, int ch) {
    return SFD_GetOutPan(ply->sfd, ch);
}
