// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_1.c */
/* CRI Sofdec handles: the vertical sync.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Counts the vertical sync; DW4 calls it SFD_VsyncSvr. */
// src: DW4 src/cri/sfdply.c SFD_VsyncSvr
void SFD_VbIn(void) {
    SFTIM_VbIn();
}
