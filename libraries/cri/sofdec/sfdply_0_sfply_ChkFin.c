// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_ChkFin.c */
/* CRI Sofdec handles: looking for the end of a movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfply_IsEtime(SfdPly *h);
int sfply_IsEtrg(SfdPly *h);
int sfply_IsStagnant(SfdPly *h);
int sfply_IsPlayTimeAutoStop(SfdPly *h);
int sfply_Fin(SfdPly *h);

/* Ends the movie when its end time has passed, its outputs have ended, its sound has stopped moving or its playing time
   is up. */
// src: DW4 src/cri/sfdply.c sfply_ChkFin
int sfply_ChkFin(SfdPly *h) {
    if (sfply_IsEtime(h) != 0 || sfply_IsEtrg(h) != 0 || sfply_IsStagnant(h) != 0 || sfply_IsPlayTimeAutoStop(h) != 0) {
        return sfply_Fin(h);
    }
    return 0;
}
