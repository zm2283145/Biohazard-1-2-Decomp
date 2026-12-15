// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_sfsee_InitHeadInf.c */
/* CRI Sofdec seeking (SFSEE): clearing the analysis.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Clears the analysis of a seek record. */
// src: DW4 src/cri/sfdrec.c sfsee_InitHeadInf
void sfsee_InitHeadInf(SfdRec *rec) {
    SfdRecSys *a = &rec->sys;
    SfdRecAudio *c = &rec->audio;
    SfdRecVideo *b = &rec->video;
    rec->state = 0;
    rec->time = 0;
    rec->unit = 0;
    SFHDS_InitFhd(&rec->hdrInf);
    a->valid = 0;
    a->time = 0;
    a->unit = 0;
    a->nvid = 0;
    a->naud = 0;
    a->scrBase = 0;
    a->ptsMin = 0;
    a->stmidVid = 0;
    a->stmidAud = 0;
    b->valid = 0;
    b->time = 0;
    b->unit = 0;
    SFTIM_InitTtu(&rec->video.stamp, 0x7FFFFFFF);
    c->valid = 0;
    c->time = 0;
    c->nch = 0;
    c->sfreq = 0;
    c->nsmpl = 0;
    c->unit = 1;
}
