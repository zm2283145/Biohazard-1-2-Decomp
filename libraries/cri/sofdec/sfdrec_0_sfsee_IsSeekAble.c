// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_sfsee_IsSeekAble.c */
/* CRI Sofdec seeking (SFSEE): whether a seek is possible.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfsee_IsHeadAnalyEnd(SfdRec *record, int *running);

/* Whether the record can turn times into positions: its analysis has ended and it has a table or a byte rate. */
// src: DW4 src/cri/sfdrec.c sfsee_IsSeekAble
void sfsee_IsSeekAble(SfdRec *record, int *ready) {
    int running;
    *ready = 0;
    if (record == 0) {
        return;
    }
    sfsee_IsHeadAnalyEnd(record, &running);
    if (running != 0) {
        if (record->delegate != 0 || record->derived > 0) {
            *ready = 1;
        }
    }
}
