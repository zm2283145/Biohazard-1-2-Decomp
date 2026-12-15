// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_InitMvInf.c */
/* CRI Sofdec handles: clearing the movie's information and the playback counts.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mps_ob.h" /* Outbreak's layout */

/* Clears what is known about the movie. */
// src: DW4 src/cri/sfdply.c sfply_InitMvInf
void sfply_InitMvInf(SfdMvInf *rec) {
    UTY_MemsetDword(rec, 0, sizeof(SfdMvInf) / 4);
    rec->width = 0;
    rec->height = 0;
    rec->mbWidth = 0;
    rec->mbHeight = 0;
    rec->bitRate = 0;
    rec->frameRate = 0;
    rec->muxRate = 0;
    rec->vbvSize = 0;
    rec->fixedFlag = 1;
    rec->audioBound = -1;
    rec->videoBound = -1;
    rec->privateBound = -1;
}

/* Clears the counts of a movie's playback. */
void sfply_InitPlyInf(SfdPlyInf *inf) {
    UTY_MemsetDword(inf, 0, sizeof(SfdPlyInf) / 4);
    inf->numTotalDec = 0;
    inf->numSkip = 0;
    inf->rsv[0] = 0;
    inf->rsv[1] = 0;
    inf->numSkipEmptyB = 0;
    inf->frmOut = 0;
    inf->bpaActive = 0;
    inf->noSupply = 0;
    inf->vidShort = 0;
    inf->noFreeFrm = 0;
    inf->lockCnt = 0;
}
