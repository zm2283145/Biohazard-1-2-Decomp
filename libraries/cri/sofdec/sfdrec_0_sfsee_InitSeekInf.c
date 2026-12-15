// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_sfsee_InitSeekInf.c */
/* CRI Sofdec seeking (SFSEE): clearing a record.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mps_ob.h" /* Outbreak's layout */

void sfsee_InitHeadInf(SfdRec *rec);

/* Clears a seek record. */
// src: DW4 src/cri/sfdrec.c sfsee_InitSeekInf
void sfsee_InitSeekInf(SfdRec *rec) {
    UTY_MemsetDword(rec, 0, sizeof(SfdRec) / 4);
    sfsee_InitHeadInf(rec);
    rec->derived = 0;
    rec->default_value = 0;
    rec->default_divisor = -8;
    rec->default_scale = 1;
    rec->id3512 = -1;
    rec->id3516 = -1;
    rec->delegate = 0;
    rec->fsize = 0;
    rec->tottime = -8;
    rec->tunit = 1;
    rec->byterate = 0;
    rec->seekpos = -1;
}
