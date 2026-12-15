// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_SFSEE_InitHn.c */
/* CRI Sofdec seeking (SFSEE): a new handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* A new handle has no seek record and no seek asked for. */
// src: DW4 src/cri/sfdrec.c SFSEE_InitHn
void SFSEE_InitHn(SfdRecSlot *slot) {
    SfdRecSub *sub = &slot->sub;
    sub->rsv = 0;
    sub->time = -3;
    sub->unit = 1;
    slot->rec = 0;
}
