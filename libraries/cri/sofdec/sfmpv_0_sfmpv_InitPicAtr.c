// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_0_sfmpv_InitPicAtr.c */
/* CRI Sofdec video: clearing the picture attributes.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mps_ob.h" /* Outbreak's layout */

/* Sets all 84 bytes of a picture's attributes to -1: not known. */
// src: DW4 src/cri/sfmpv.c sfmpv_InitPicAtr
void sfmpv_InitPicAtr(M2vPicAtr *info) {
    UTY_MemsetDword(info, -1, 21);
}
