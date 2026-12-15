// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_TrCreate.c */
/* CRI Sofdec handles: creating the elements.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Creates the elements. */
// src: DW4 src/cri/sfdply.c sfply_TrCreate
int sfply_TrCreate(SfdPly *h) {
    return SFTRN_CallTrSetup(h, 3);
}
