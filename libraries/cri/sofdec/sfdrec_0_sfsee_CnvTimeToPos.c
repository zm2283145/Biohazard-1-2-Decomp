// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_sfsee_CnvTimeToPos.c */
/* CRI Sofdec seeking (SFSEE): working out the position of a time.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

void sfsee_SearchTimeToPos(int delegate, int scale, int divisor, int *out);

/* The position of a time in the file, by the table or the byte rate. */
// src: DW4 src/cri/sfdrec.c sfsee_CnvTimeToPos
void sfsee_CnvTimeToPos(SfdRec *record, int scale, int divisor, int *out) {
    int delegate = record->delegate;
    if (delegate != 0) {
        sfsee_SearchTimeToPos(delegate, scale, divisor, out);
        return;
    }
    *out = UTY_MulDiv(record->derived, scale, divisor);
}
