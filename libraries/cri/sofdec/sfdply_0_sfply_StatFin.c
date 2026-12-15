// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_StatFin.c */
/* CRI Sofdec handles: the step of an ended movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* The step of a movie that has ended: it stays so. */
// src: DW4 src/cri/sfdply.c sfply_StatFin
int sfply_StatFin(SfdPly *h) {
    return h->stat;
}
